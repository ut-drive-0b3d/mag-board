# mag

Firmware standalone per STM32F446RCTx.

## Compilazione su Debian

Su Debian x86-64, installa le dipendenze di sistema.

```sh
sudo apt update
sudo apt install --no-install-recommends ca-certificates make python3
```

Dalla radice del repository, esegui il build.

```sh
python3 build.py
```

Al primo avvio, lo script scarica Arm GNU Toolchain 9-2020-q2-update, verifica il checksum SHA-256 e la salva in `.temp/toolchains/`. I build successivi riusano la toolchain locale.

Il build genera `mag.elf`, `mag.hex` e `mag.map` in `.build/app/`. Per ripartire da una compilazione pulita, usa `python3 build.py clean` prima del build.

## GitHub Actions

Il [workflow Build mag](.github/workflows/build.yml) esegue `python3 build.py` in un container Debian 13 a ogni push. Dopo un build riuscito, trovi ELF, HEX e mappa nell’artefatto **mag-firmware** della relativa esecuzione nella scheda **Actions**.

La cartella `.utils/`, incluso il file SVD, è riservata al debug di sviluppo. L’esportazione dei sorgenti la esclude tramite `.gitattributes`.

## Licenza

Il codice e la documentazione originali di mag sono distribuiti con licenza [MIT](LICENSE). I componenti di terzi mantengono le condizioni riportate in [THIRD_PARTY_NOTICES.txt](THIRD_PARTY_NOTICES.txt), compresa la limitazione all’uso su dispositivi ST del codice CubeMX ed EEPROM interessato.

Gli artefatti GitHub Actions includono gli avvisi del firmware e quelli della toolchain. Se distribuisci un build locale, allega `LICENSE`, `THIRD_PARTY_NOTICES.txt` e il file `share/doc/gcc-arm-none-eabi/license.txt` della toolchain usata.
