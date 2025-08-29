################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Inc/ard_inc/vendor/BMP388_STM32_HAL/BMP388.c 

OBJS += \
./Core/Inc/ard_inc/vendor/BMP388_STM32_HAL/BMP388.o 

C_DEPS += \
./Core/Inc/ard_inc/vendor/BMP388_STM32_HAL/BMP388.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Inc/ard_inc/vendor/BMP388_STM32_HAL/%.o Core/Inc/ard_inc/vendor/BMP388_STM32_HAL/%.su Core/Inc/ard_inc/vendor/BMP388_STM32_HAL/%.cyclo: ../Core/Inc/ard_inc/vendor/BMP388_STM32_HAL/%.c Core/Inc/ard_inc/vendor/BMP388_STM32_HAL/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F446xx -c -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I../FATFS/Target -I../FATFS/App -I../Middlewares/Third_Party/FatFs/src -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-Inc-2f-ard_inc-2f-vendor-2f-BMP388_STM32_HAL

clean-Core-2f-Inc-2f-ard_inc-2f-vendor-2f-BMP388_STM32_HAL:
	-$(RM) ./Core/Inc/ard_inc/vendor/BMP388_STM32_HAL/BMP388.cyclo ./Core/Inc/ard_inc/vendor/BMP388_STM32_HAL/BMP388.d ./Core/Inc/ard_inc/vendor/BMP388_STM32_HAL/BMP388.o ./Core/Inc/ard_inc/vendor/BMP388_STM32_HAL/BMP388.su

.PHONY: clean-Core-2f-Inc-2f-ard_inc-2f-vendor-2f-BMP388_STM32_HAL

