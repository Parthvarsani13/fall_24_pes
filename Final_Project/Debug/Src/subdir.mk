################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (12.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Src/bme.c \
../Src/buzzer.c \
../Src/circular_buffer.c \
../Src/command.c \
../Src/dht11.c \
../Src/hexdump.c \
../Src/i2c.c \
../Src/ldr.c \
../Src/led.c \
../Src/main.c \
../Src/syscalls.c \
../Src/sysmem.c \
../Src/test.c \
../Src/tmp36.c \
../Src/usart.c 

OBJS += \
./Src/bme.o \
./Src/buzzer.o \
./Src/circular_buffer.o \
./Src/command.o \
./Src/dht11.o \
./Src/hexdump.o \
./Src/i2c.o \
./Src/ldr.o \
./Src/led.o \
./Src/main.o \
./Src/syscalls.o \
./Src/sysmem.o \
./Src/test.o \
./Src/tmp36.o \
./Src/usart.o 

C_DEPS += \
./Src/bme.d \
./Src/buzzer.d \
./Src/circular_buffer.d \
./Src/command.d \
./Src/dht11.d \
./Src/hexdump.d \
./Src/i2c.d \
./Src/ldr.d \
./Src/led.d \
./Src/main.d \
./Src/syscalls.d \
./Src/sysmem.d \
./Src/test.d \
./Src/tmp36.d \
./Src/usart.d 


# Each subdirectory must supply rules for building sources it contributes
Src/%.o Src/%.su Src/%.cyclo: ../Src/%.c Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m0 -std=gnu11 -g3 -DDEBUG -DSTM32 -DSTM32F0 -DNUCLEO_F091RC -DSTM32F091RCTx -DSTM32F091xC -c -I../Inc -I../CMSIS -O0 -ffunction-sections -fdata-sections -Wall -Werror -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-Src

clean-Src:
	-$(RM) ./Src/bme.cyclo ./Src/bme.d ./Src/bme.o ./Src/bme.su ./Src/buzzer.cyclo ./Src/buzzer.d ./Src/buzzer.o ./Src/buzzer.su ./Src/circular_buffer.cyclo ./Src/circular_buffer.d ./Src/circular_buffer.o ./Src/circular_buffer.su ./Src/command.cyclo ./Src/command.d ./Src/command.o ./Src/command.su ./Src/dht11.cyclo ./Src/dht11.d ./Src/dht11.o ./Src/dht11.su ./Src/hexdump.cyclo ./Src/hexdump.d ./Src/hexdump.o ./Src/hexdump.su ./Src/i2c.cyclo ./Src/i2c.d ./Src/i2c.o ./Src/i2c.su ./Src/ldr.cyclo ./Src/ldr.d ./Src/ldr.o ./Src/ldr.su ./Src/led.cyclo ./Src/led.d ./Src/led.o ./Src/led.su ./Src/main.cyclo ./Src/main.d ./Src/main.o ./Src/main.su ./Src/syscalls.cyclo ./Src/syscalls.d ./Src/syscalls.o ./Src/syscalls.su ./Src/sysmem.cyclo ./Src/sysmem.d ./Src/sysmem.o ./Src/sysmem.su ./Src/test.cyclo ./Src/test.d ./Src/test.o ./Src/test.su ./Src/tmp36.cyclo ./Src/tmp36.d ./Src/tmp36.o ./Src/tmp36.su ./Src/usart.cyclo ./Src/usart.d ./Src/usart.o ./Src/usart.su

.PHONY: clean-Src

