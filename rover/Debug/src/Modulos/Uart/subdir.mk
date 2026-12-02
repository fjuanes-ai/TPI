################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
CPP_SRCS += \
../src/Modulos/Uart/colacircular.cpp \
../src/Modulos/Uart/uart.cpp 

CPP_DEPS += \
./src/Modulos/Uart/colacircular.d \
./src/Modulos/Uart/uart.d 

OBJS += \
./src/Modulos/Uart/colacircular.o \
./src/Modulos/Uart/uart.o 


# Each subdirectory must supply rules for building sources it contributes
src/Modulos/Uart/%.o: ../src/Modulos/Uart/%.cpp src/Modulos/Uart/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: MCU C++ Compiler'
	arm-none-eabi-c++ -DDEBUG -D__CODE_RED -D__NEWLIB__ -DCORE_M0PLUS -D__MTB_BUFFER_SIZE=256 -D__USE_ROMDIVIDE -DCPP_USE_HEAP -D__LPC84X__ -I"C:\Users\mateo\Documents\Electronica\Info2\LPC845\rover\src" -I"C:\Users\mateo\Documents\Electronica\Info2\LPC845\rover\src\Aplicacion" -I"C:\Users\mateo\Documents\Electronica\Info2\LPC845\rover\src\Drivers" -I"C:\Users\mateo\Documents\Electronica\Info2\LPC845\rover\src\Modulos" -O0 -fno-common -g3 -gdwarf-4 -Wall -c -fmessage-length=0 -fno-builtin -ffunction-sections -fdata-sections -fno-rtti -fno-exceptions -fmerge-constants -fmacro-prefix-map="$(<D)/"= -mcpu=cortex-m0 -mthumb -fstack-usage -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@:%.o=%.o)" -MT"$(@:%.o=%.d)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-src-2f-Modulos-2f-Uart

clean-src-2f-Modulos-2f-Uart:
	-$(RM) ./src/Modulos/Uart/colacircular.d ./src/Modulos/Uart/colacircular.o ./src/Modulos/Uart/uart.d ./src/Modulos/Uart/uart.o

.PHONY: clean-src-2f-Modulos-2f-Uart

