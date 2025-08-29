################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Inc/ard_inc/vendor/stm32_lsm6dso/lsm6dso.c \
../Core/Inc/ard_inc/vendor/stm32_lsm6dso/lsm6dso_reg.c 

OBJS += \
./Core/Inc/ard_inc/vendor/stm32_lsm6dso/lsm6dso.o \
./Core/Inc/ard_inc/vendor/stm32_lsm6dso/lsm6dso_reg.o 

C_DEPS += \
./Core/Inc/ard_inc/vendor/stm32_lsm6dso/lsm6dso.d \
./Core/Inc/ard_inc/vendor/stm32_lsm6dso/lsm6dso_reg.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Inc/ard_inc/vendor/stm32_lsm6dso/%.o Core/Inc/ard_inc/vendor/stm32_lsm6dso/%.su Core/Inc/ard_inc/vendor/stm32_lsm6dso/%.cyclo: ../Core/Inc/ard_inc/vendor/stm32_lsm6dso/%.c Core/Inc/ard_inc/vendor/stm32_lsm6dso/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F446xx -c -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I../FATFS/Target -I../FATFS/App -I../Middlewares/Third_Party/FatFs/src -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-Inc-2f-ard_inc-2f-vendor-2f-stm32_lsm6dso

clean-Core-2f-Inc-2f-ard_inc-2f-vendor-2f-stm32_lsm6dso:
	-$(RM) ./Core/Inc/ard_inc/vendor/stm32_lsm6dso/lsm6dso.cyclo ./Core/Inc/ard_inc/vendor/stm32_lsm6dso/lsm6dso.d ./Core/Inc/ard_inc/vendor/stm32_lsm6dso/lsm6dso.o ./Core/Inc/ard_inc/vendor/stm32_lsm6dso/lsm6dso.su ./Core/Inc/ard_inc/vendor/stm32_lsm6dso/lsm6dso_reg.cyclo ./Core/Inc/ard_inc/vendor/stm32_lsm6dso/lsm6dso_reg.d ./Core/Inc/ard_inc/vendor/stm32_lsm6dso/lsm6dso_reg.o ./Core/Inc/ard_inc/vendor/stm32_lsm6dso/lsm6dso_reg.su

.PHONY: clean-Core-2f-Inc-2f-ard_inc-2f-vendor-2f-stm32_lsm6dso

