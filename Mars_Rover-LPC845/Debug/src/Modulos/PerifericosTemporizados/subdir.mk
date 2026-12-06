################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
CPP_SRCS += \
../src/Modulos/PerifericosTemporizados/PerifericoTemporizado.cpp 

CPP_DEPS += \
./src/Modulos/PerifericosTemporizados/PerifericoTemporizado.d 

OBJS += \
./src/Modulos/PerifericosTemporizados/PerifericoTemporizado.o 


# Each subdirectory must supply rules for building sources it contributes
src/Modulos/PerifericosTemporizados/%.o: ../src/Modulos/PerifericosTemporizados/%.cpp src/Modulos/PerifericosTemporizados/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: MCU C++ Compiler'
	arm-none-eabi-c++ -DDEBUG -D__CODE_RED -D__NEWLIB__ -DCORE_M0PLUS -D__MTB_BUFFER_SIZE=256 -D__USE_ROMDIVIDE -DCPP_USE_HEAP -D__LPC84X__ -I"C:\Users\mateo\Documents\Electronica\Info2\LPC845\Mars_Rover-LPC845\src\Aplicacion" -I"C:\Users\mateo\Documents\Electronica\Info2\LPC845\Mars_Rover-LPC845\inc\Drivers" -I"C:\Users\mateo\Documents\Electronica\Info2\LPC845\Mars_Rover-LPC845\src\Modulos" -I"C:\Users\mateo\Documents\Electronica\Info2\LPC845\Mars_Rover-LPC845\inc\Aplicacion" -I"C:\Users\mateo\Documents\Electronica\Info2\LPC845\Mars_Rover-LPC845\inc\Modulos" -I"C:\Users\mateo\Documents\Electronica\Info2\LPC845\Mars_Rover-LPC845\src\Drivers" -I"C:\Users\mateo\Documents\Electronica\Info2\LPC845\Mars_Rover-LPC845\src\Modulos\DigitalOut" -I"C:\Users\mateo\Documents\Electronica\Info2\LPC845\Mars_Rover-LPC845\src\Modulos\Gpio" -I"C:\Users\mateo\Documents\Electronica\Info2\LPC845\Mars_Rover-LPC845\src\Modulos\paso_a_paso" -I"C:\Users\mateo\Documents\Electronica\Info2\LPC845\Mars_Rover-LPC845\src\Modulos\Uart" -I"C:\Users\mateo\Documents\Electronica\Info2\LPC845\Mars_Rover-LPC845\inc\Modulos\DigitalOut" -I"C:\Users\mateo\Documents\Electronica\Info2\LPC845\Mars_Rover-LPC845\inc\Modulos\Gpio" -I"C:\Users\mateo\Documents\Electronica\Info2\LPC845\Mars_Rover-LPC845\inc\Modulos\paso_a_paso" -I"C:\Users\mateo\Documents\Electronica\Info2\LPC845\Mars_Rover-LPC845\inc\Modulos\Uart" -I"C:\Users\mateo\Documents\Electronica\Info2\LPC845\Mars_Rover-LPC845\inc\Modulos\io" -I"C:\Users\mateo\Documents\Electronica\Info2\LPC845\Mars_Rover-LPC845\src\Modulos\PerifericosTemporizados" -I"C:\Users\mateo\Documents\Electronica\Info2\LPC845\Mars_Rover-LPC845\inc\Modulos\PerifericosTemporizados" -I"C:\Users\mateo\Documents\Electronica\Info2\LPC845\Mars_Rover-LPC845\inc\Drivers\Oscilador" -I"C:\Users\mateo\Documents\Electronica\Info2\LPC845\Mars_Rover-LPC845\src\Drivers\SwitchMatrix" -I"C:\Users\mateo\Documents\Electronica\Info2\LPC845\Mars_Rover-LPC845\src\Drivers\Systick" -I"C:\Users\mateo\Documents\Electronica\Info2\LPC845\Mars_Rover-LPC845\inc\Drivers\SwitchMatrix" -I"C:\Users\mateo\Documents\Electronica\Info2\LPC845\Mars_Rover-LPC845\inc\Drivers\Systick" -I"C:\Users\mateo\Documents\Electronica\Info2\LPC845\Mars_Rover-LPC845\src\Drivers\Oscilador" -O0 -fno-common -g3 -gdwarf-4 -Wall -c -fmessage-length=0 -fno-builtin -ffunction-sections -fdata-sections -fno-rtti -fno-exceptions -fmerge-constants -fmacro-prefix-map="$(<D)/"= -mcpu=cortex-m0 -mthumb -fstack-usage -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@:%.o=%.o)" -MT"$(@:%.o=%.d)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-src-2f-Modulos-2f-PerifericosTemporizados

clean-src-2f-Modulos-2f-PerifericosTemporizados:
	-$(RM) ./src/Modulos/PerifericosTemporizados/PerifericoTemporizado.d ./src/Modulos/PerifericosTemporizados/PerifericoTemporizado.o

.PHONY: clean-src-2f-Modulos-2f-PerifericosTemporizados

