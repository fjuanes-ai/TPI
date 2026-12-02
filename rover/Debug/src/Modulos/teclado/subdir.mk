################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
CPP_SRCS += \
../src/Modulos/teclado/teclado.cpp 

CPP_DEPS += \
./src/Modulos/teclado/teclado.d 

OBJS += \
./src/Modulos/teclado/teclado.o 


# Each subdirectory must supply rules for building sources it contributes
src/Modulos/teclado/%.o: ../src/Modulos/teclado/%.cpp src/Modulos/teclado/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: MCU C++ Compiler'
	arm-none-eabi-c++ -DDEBUG -D__CODE_RED -D__NEWLIB__ -DCORE_M0PLUS -D__MTB_BUFFER_SIZE=256 -D__USE_ROMDIVIDE -DCPP_USE_HEAP -D__LPC84X__ -I"C:\Users\mateo\Documents\Electronica\Info2\LPC845\rover\src" -I"C:\Users\mateo\Documents\Electronica\Info2\LPC845\rover\src\Aplicacion" -I"C:\Users\mateo\Documents\Electronica\Info2\LPC845\rover\src\Drivers" -I"C:\Users\mateo\Documents\Electronica\Info2\LPC845\rover\src\Modulos" -O0 -fno-common -g3 -gdwarf-4 -Wall -c -fmessage-length=0 -fno-builtin -ffunction-sections -fdata-sections -fno-rtti -fno-exceptions -fmerge-constants -fmacro-prefix-map="$(<D)/"= -mcpu=cortex-m0 -mthumb -fstack-usage -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@:%.o=%.o)" -MT"$(@:%.o=%.d)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-src-2f-Modulos-2f-teclado

clean-src-2f-Modulos-2f-teclado:
	-$(RM) ./src/Modulos/teclado/teclado.d ./src/Modulos/teclado/teclado.o

.PHONY: clean-src-2f-Modulos-2f-teclado

