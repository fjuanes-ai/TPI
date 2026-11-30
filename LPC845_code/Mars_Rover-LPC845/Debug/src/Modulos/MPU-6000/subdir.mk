################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
CPP_SRCS += \
../src/Modulos/MPU-6000/Mpu6000.cpp 

CPP_DEPS += \
./src/Modulos/MPU-6000/Mpu6000.d 

OBJS += \
./src/Modulos/MPU-6000/Mpu6000.o 


# Each subdirectory must supply rules for building sources it contributes
src/Modulos/MPU-6000/%.o: ../src/Modulos/MPU-6000/%.cpp src/Modulos/MPU-6000/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: MCU C++ Compiler'
	arm-none-eabi-c++ -DDEBUG -D__CODE_RED -D__NEWLIB__ -DCORE_M0PLUS -D__MTB_BUFFER_SIZE=256 -D__USE_ROMDIVIDE -DCPP_USE_HEAP -D__LPC84X__ -I"/home/francisco/Documents/MCUXpresso_25.6.136/workspace/Mars_Rover-LPC845/inc" -O0 -fno-common -g3 -gdwarf-4 -Wall -c -fmessage-length=0 -fno-builtin -ffunction-sections -fdata-sections -fno-rtti -fno-exceptions -fmerge-constants -fmacro-prefix-map="$(<D)/"= -mcpu=cortex-m0 -mthumb -fstack-usage -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@:%.o=%.o)" -MT"$(@:%.o=%.d)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-src-2f-Modulos-2f-MPU-2d-6000

clean-src-2f-Modulos-2f-MPU-2d-6000:
	-$(RM) ./src/Modulos/MPU-6000/Mpu6000.d ./src/Modulos/MPU-6000/Mpu6000.o

.PHONY: clean-src-2f-Modulos-2f-MPU-2d-6000

