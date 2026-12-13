.DEFAULT_GOAL := all

TARGET := mag
BUILD_DIR := .build/app
OBJ_DIR := $(BUILD_DIR)/obj
PYTHON ?= python
CROSS_COMPILE ?= arm-none-eabi-
CC := $(CROSS_COMPILE)gcc
OBJCOPY := $(CROSS_COMPILE)objcopy
SIZE := $(CROSS_COMPILE)size
DEBUG ?= 1
OPT ?= -Og

HAL_DIR := Drivers/STM32F4xx_HAL_Driver
DEVICE_DIR := Drivers/CMSIS/Device/ST/STM32F4xx
LDSCRIPT := STM32F446RCTx.ld
STARTUP := $(DEVICE_DIR)/Source/Templates/gcc/startup_stm32f446xx.s

C_SOURCES := \
  Src/adc.c \
  Src/crc.c \
  Src/dma.c \
  Src/gpio.c \
  Src/main.c \
  Src/stm32f4xx_hal_msp.c \
  Src/stm32f4xx_hal_timebase_TIM.c \
  Src/stm32f4xx_it.c \
  Src/system_stm32f4xx.c \
  Src/tim.c \
  Src/usart.c \
  Appl/analog_input.c \
  Appl/analog_input_driver.c \
  Appl/appl.c \
  Appl/buzzer.c \
  Appl/dig_in.c \
  Appl/dig_in_conf.c \
  Appl/dig_out.c \
  Appl/dig_out_conf.c \
  Appl/eeprom.c \
  Appl/leds.c \
  Appl/mag.c \
  Appl/posx.c \
  Appl/system.c \
  Appl/SYSTEM_STRUCTS/EEvar.c \
  Appl/SYSTEM_STRUCTS/HW.c \
  Appl/SYSTEM_STRUCTS/Stats.c \
  Appl/SYSTEM_STRUCTS/SYSTEM_DATA.c \
  Appl/SYSTEM_STRUCTS/SYSTEM_STRUCTS.c \
  Appl/checksum/Checksum16.c \
  Appl/checksum/Checksum32.c \
  Appl/main_comm/MAIN_COMM.c \
  Appl/main_comm/MAIN_COMM_Info.c \
  Appl/main_comm/MAIN_COMM_Status.c \
  Appl/main_comm/MAIN_COMM_StatusLegacy.c \
  Appl/main_comm/MAIN_COMM_User_Slave.c \
  Appl/rfid_reader/RFID_READER.c \
  Appl/utils/utils.c
HAL_MODULES := hal hal_adc hal_adc_ex hal_cortex hal_crc hal_dma hal_dma_ex \
               hal_flash hal_flash_ex hal_flash_ramfunc hal_gpio hal_pwr hal_pwr_ex \
               hal_rcc hal_rcc_ex hal_tim hal_tim_ex hal_uart
C_SOURCES += $(addprefix $(HAL_DIR)/Src/stm32f4xx_,$(addsuffix .c,$(HAL_MODULES)))

INCLUDE_DIRS := Inc Appl Appl/SYSTEM_STRUCTS Appl/checksum Appl/main_comm \
                Appl/rfid_reader Appl/utils $(HAL_DIR)/Inc $(HAL_DIR)/Inc/Legacy \
                $(DEVICE_DIR)/Include Drivers/CMSIS/Include
CPPFLAGS += -DSTM32F446xx -DUSE_HAL_DRIVER -DHSE_VALUE=8000000 $(addprefix -I,$(INCLUDE_DIRS))
MCU := -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard
# ARMCC used minimum-size enums. Match its data layout for shared structures.
CFLAGS += $(MCU) $(OPT) -std=c11 -fshort-enums -fdata-sections -ffunction-sections -Wall
ASFLAGS += $(MCU)
ifeq ($(DEBUG),1)
CFLAGS += -g
ASFLAGS += -g
endif
LDFLAGS += $(MCU) --specs=nano.specs --specs=nosys.specs -T$(LDSCRIPT) \
           -Wl,--gc-sections,-Map=$(BUILD_DIR)/$(TARGET).map
LDLIBS += -lm

ELF := $(BUILD_DIR)/$(TARGET).elf
HEX := $(BUILD_DIR)/$(TARGET).hex
OBJECTS := $(addprefix $(OBJ_DIR)/,$(C_SOURCES:.c=.o) $(STARTUP:.s=.o))
OBJ_DIRS := $(sort $(patsubst %/,%,$(dir $(OBJECTS))))

.PHONY: all clean
all: $(ELF) $(HEX)

$(ELF): $(OBJECTS) $(LDSCRIPT) Makefile.mk
	$(CC) $(OBJECTS) $(LDFLAGS) $(LDLIBS) -o $@
	$(SIZE) $@

$(HEX): $(ELF)
	$(OBJCOPY) -O ihex $< $@

.SECONDEXPANSION:
$(OBJ_DIR)/%.o: %.c Makefile.mk | $$(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

$(OBJ_DIR)/%.o: %.s Makefile.mk | $$(@D)
	$(CC) $(CPPFLAGS) $(ASFLAGS) -x assembler-with-cpp -MMD -MP -c $< -o $@

$(OBJ_DIRS):
	@$(PYTHON) -c "from pathlib import Path; Path(r'$@').mkdir(parents=True, exist_ok=True)"

clean:
	@$(PYTHON) -c "from pathlib import Path; import shutil; p = Path('.build/app'); assert p.resolve() == Path.cwd().resolve() / p; shutil.rmtree(p) if p.exists() else None"

-include $(OBJECTS:.o=.d)
