################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Librerias/SSD1306.c \
../Core/Librerias/delays.c \
../Core/Librerias/fonts.c \
../Core/Librerias/keypad.c \
../Core/Librerias/stepper.c 

OBJS += \
./Core/Librerias/SSD1306.o \
./Core/Librerias/delays.o \
./Core/Librerias/fonts.o \
./Core/Librerias/keypad.o \
./Core/Librerias/stepper.o 

C_DEPS += \
./Core/Librerias/SSD1306.d \
./Core/Librerias/delays.d \
./Core/Librerias/fonts.d \
./Core/Librerias/keypad.d \
./Core/Librerias/stepper.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Librerias/%.o Core/Librerias/%.su Core/Librerias/%.cyclo: ../Core/Librerias/%.c Core/Librerias/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F103xB -c -I../Core/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy -I../Drivers/STM32F1xx_HAL_Driver/Inc -I../Drivers/CMSIS/Device/ST/STM32F1xx/Include -I../Drivers/CMSIS/Include -I"C:/Users/DELL/Desktop/withoutoled/oled_canal/blue/Core/Librerias" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-Core-2f-Librerias

clean-Core-2f-Librerias:
	-$(RM) ./Core/Librerias/SSD1306.cyclo ./Core/Librerias/SSD1306.d ./Core/Librerias/SSD1306.o ./Core/Librerias/SSD1306.su ./Core/Librerias/delays.cyclo ./Core/Librerias/delays.d ./Core/Librerias/delays.o ./Core/Librerias/delays.su ./Core/Librerias/fonts.cyclo ./Core/Librerias/fonts.d ./Core/Librerias/fonts.o ./Core/Librerias/fonts.su ./Core/Librerias/keypad.cyclo ./Core/Librerias/keypad.d ./Core/Librerias/keypad.o ./Core/Librerias/keypad.su ./Core/Librerias/stepper.cyclo ./Core/Librerias/stepper.d ./Core/Librerias/stepper.o ./Core/Librerias/stepper.su

.PHONY: clean-Core-2f-Librerias

