#!/usr/bin/env python3
"""Build the standalone mag firmware with GNU Make and Arm GCC."""

import argparse
import hashlib
import os
from pathlib import Path
import platform
import shutil
import subprocess
import sys
import tarfile
from urllib.request import urlopen
from uuid import uuid4
from zipfile import BadZipFile, ZipFile


ROOT = Path(__file__).resolve().parent
TOOLS = ROOT / ".temp" / "toolchains"
GCC_NAME = "gcc-arm-none-eabi-9-2020-q2-update"
GCC_DOWNLOADS = {
    "win32": (f"{GCC_NAME}-win32", ".zip",
              "49d6029ecd176deaa437a15b3404f54792079a39f3b23cb46381b0e6fbbe9070"),
    "linux": (GCC_NAME, "-x86_64-linux.tar.bz2",
              "5adc2ee03904571c2de79d5cfc0f7fe2a5c5f54f44da5b645c17ee57b217f11f"),
}
GCC_BASE_URL = "https://developer.arm.com/-/media/Files/downloads/gnu-rm/9-2020q2"
MAKE_NAME = "xpack-windows-build-tools-4.4.1-3"
MAKE_URL = (
    "https://github.com/xpack-dev-tools/windows-build-tools-xpack/releases/download/"
    f"v4.4.1-3/{MAKE_NAME}-win32-x64.zip"
)
MAKE_SHA256 = "113d4dfdbbc56dc9b865c9f75d38cd0da82f0d7094187e6f7a803fe6eef1d218"
GCC_PROGRAMS = ("arm-none-eabi-gcc", "arm-none-eabi-objcopy", "arm-none-eabi-size")


def has_programs(directory, names):
    return all(shutil.which(name, path=str(directory)) for name in names)


def install_tools(name, programs, url, checksum):
    destination = TOOLS / name
    for candidate in (destination, *TOOLS.glob(f"{name}.*")):
        bin_dir = candidate / "bin"
        if has_programs(bin_dir, programs):
            return bin_dir

    install_id = uuid4().hex
    staging = TOOLS / f".install-{install_id}"
    # Inherit the workspace ACL. TemporaryDirectory makes Windows folders private.
    staging.mkdir(parents=True)
    print(f"Download {name}", flush=True)
    try:
        archive = staging / url.rsplit("/", 1)[-1]
        sha256 = hashlib.sha256()
        with urlopen(url, timeout=120) as response, archive.open("wb") as file:
            while chunk := response.read(256 * 1024):
                sha256.update(chunk)
                file.write(chunk)
        if sha256.hexdigest() != checksum:
            raise ValueError(f"Checksum SHA-256 non valido per {name}.")

        extracted = staging / "extracted"
        if archive.suffix == ".zip":
            with ZipFile(archive) as source:
                source.extractall(extracted)
        else:
            with tarfile.open(archive, "r:bz2") as source:
                source.extractall(extracted)
        source_dir = extracted if (extracted / "bin").is_dir() else extracted / name
        if not has_programs(source_dir / "bin", programs):
            raise ValueError(f"Archivio incompleto per {name}.")
        try:
            source_dir.rename(destination)
        except FileExistsError:
            if has_programs(destination / "bin", programs):
                return destination / "bin"
            destination = TOOLS / f"{name}.{install_id}"
            source_dir.rename(destination)
        return destination / "bin"
    finally:
        shutil.rmtree(staging)


def build_environment(target):
    env = os.environ.copy()
    path = env.get("PATH", os.defpath)
    required = ("make", *GCC_PROGRAMS) if target == "app" else ("make",)
    if os.name == "nt" and not shutil.which("make", path=path):
        make_bin = install_tools(MAKE_NAME, ("make",), MAKE_URL, MAKE_SHA256)
        path = os.pathsep.join((str(make_bin), path))

    gcc_download = GCC_DOWNLOADS.get(sys.platform)
    if target == "app" and gcc_download and (os.name == "nt" or platform.machine().lower() in ("amd64", "x86_64")):
        gcc_name, archive_suffix, checksum = gcc_download
        gcc_url = f"{GCC_BASE_URL}/{gcc_name}{archive_suffix}"
        gcc_bin = install_tools(gcc_name, GCC_PROGRAMS, gcc_url, checksum)
        path = os.pathsep.join((str(gcc_bin), path))

    missing = [program for program in required if not shutil.which(program, path=path)]
    if missing:
        raise FileNotFoundError("Strumenti mancanti nel PATH: " + ", ".join(missing))
    env["PATH"] = path
    return shutil.which("make", path=path), env


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("target", choices=("app", "clean"), default="app", nargs="?")
    parser.add_argument("-j", "--jobs", type=int, default=min(8, os.cpu_count() or 1))
    args = parser.parse_args()
    if args.jobs < 1:
        parser.error("--jobs richiede un valore positivo")

    try:
        make, env = build_environment(args.target)
        command = [make, "-f", "Makefile.mk", "-j", str(args.jobs),
                   f"PYTHON=\"{sys.executable}\"", "all" if args.target == "app" else "clean"]
        return subprocess.run(command, cwd=ROOT, env=env).returncode
    except (OSError, ValueError, BadZipFile, tarfile.TarError) as error:
        print(f"Build mag: {error}", file=sys.stderr)
        return 1


if __name__ == "__main__":
    sys.exit(main())
