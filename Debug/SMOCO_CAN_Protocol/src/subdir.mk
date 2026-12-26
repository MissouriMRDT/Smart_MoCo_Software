################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../SMOCO_CAN_Protocol/src/can.c 

OBJS += \
./SMOCO_CAN_Protocol/src/can.o 

C_DEPS += \
./SMOCO_CAN_Protocol/src/can.d 


# Each subdirectory must supply rules for building sources it contributes
SMOCO_CAN_Protocol/src/%.o SMOCO_CAN_Protocol/src/%.su SMOCO_CAN_Protocol/src/%.cyclo: ../SMOCO_CAN_Protocol/src/%.c SMOCO_CAN_Protocol/src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m0 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F072xB -c -I../Core/Inc -I../Drivers/STM32F0xx_HAL_Driver/Inc -I../Drivers/STM32F0xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F0xx/Include -I../Drivers/CMSIS/Include -I"C:/Users/gavin/Desktop/MRDT/Smart_MoCo_Software/SMOCO_CAN_Protocol/inc" -I"C:/Users/gavin/Desktop/MRDT/Smart_MoCo_Software/SMOCO_CAN_Protocol/src" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-SMOCO_CAN_Protocol-2f-src

clean-SMOCO_CAN_Protocol-2f-src:
	-$(RM) ./SMOCO_CAN_Protocol/src/can.cyclo ./SMOCO_CAN_Protocol/src/can.d ./SMOCO_CAN_Protocol/src/can.o ./SMOCO_CAN_Protocol/src/can.su

.PHONY: clean-SMOCO_CAN_Protocol-2f-src

