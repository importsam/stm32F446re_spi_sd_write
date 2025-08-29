################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Src/ard_src/ard_periph_bmp388.c 

OBJS += \
./Core/Src/ard_src/ard_periph_bmp388.o 

C_DEPS += \
./Core/Src/ard_src/ard_periph_bmp388.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Src/ard_src/%.o Core/Src/ard_src/%.su Core/Src/ard_src/%.cyclo: ../Core/Src/ard_src/%.c Core/Src/ard_src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F446xx -c -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I../FATFS/Target -I../FATFS/App -I../Middlewares/Third_Party/FatFs/src -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-Src-2f-ard_src

clean-Core-2f-Src-2f-ard_src:
	-$(RM) ./Core/Src/ard_src/ard_periph_bmp388.cyclo ./Core/Src/ard_src/ard_periph_bmp388.d ./Core/Src/ard_src/ard_periph_bmp388.o ./Core/Src/ard_src/ard_periph_bmp388.su

.PHONY: clean-Core-2f-Src-2f-ard_src

