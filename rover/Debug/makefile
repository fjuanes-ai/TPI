################################################################################
# Automatically-generated file. Do not edit!
################################################################################

-include ../makefile.init

RM := rm -rf

# All of the sources participating in the build are defined here
-include sources.mk
-include src/Modulos/teclado/subdir.mk
-include src/Modulos/paso_a_paso/subdir.mk
-include src/Modulos/dac/subdir.mk
-include src/Modulos/adc/subdir.mk
-include src/Modulos/Uart/subdir.mk
-include src/Modulos/Timer/subdir.mk
-include src/Modulos/PuenteH/subdir.mk
-include src/Modulos/PerifericosTemporizados/subdir.mk
-include src/Modulos/PWM/subdir.mk
-include src/Modulos/IntExt/subdir.mk
-include src/Modulos/I2C/subdir.mk
-include src/Modulos/Gpio/subdir.mk
-include src/Modulos/DigitalOut/subdir.mk
-include src/Modulos/DigitalIn/subdir.mk
-include src/Drivers/Systick/subdir.mk
-include src/Drivers/Swm/subdir.mk
-include src/Drivers/Oscilador/subdir.mk
-include src/Drivers/subdir.mk
-include src/Aplicacion/subdir.mk
ifneq ($(MAKECMDGOALS),clean)
ifneq ($(strip $(C++M_DEPS)),)
-include $(C++M_DEPS)
endif
ifneq ($(strip $(C++_DEPS)),)
-include $(C++_DEPS)
endif
ifneq ($(strip $(CCM_DEPS)),)
-include $(CCM_DEPS)
endif
ifneq ($(strip $(CC_DEPS)),)
-include $(CC_DEPS)
endif
ifneq ($(strip $(CPP_DEPS)),)
-include $(CPP_DEPS)
endif
ifneq ($(strip $(CXXM_DEPS)),)
-include $(CXXM_DEPS)
endif
ifneq ($(strip $(CXX_DEPS)),)
-include $(CXX_DEPS)
endif
ifneq ($(strip $(C_DEPS)),)
-include $(C_DEPS)
endif
ifneq ($(strip $(C_UPPER_DEPS)),)
-include $(C_UPPER_DEPS)
endif
endif

-include ../makefile.defs

OPTIONAL_TOOL_DEPS := \
$(wildcard ../makefile.defs) \
$(wildcard ../makefile.init) \
$(wildcard ../makefile.targets) \


BUILD_ARTIFACT_NAME := rover
BUILD_ARTIFACT_EXTENSION := axf
BUILD_ARTIFACT_PREFIX :=
BUILD_ARTIFACT := $(BUILD_ARTIFACT_PREFIX)$(BUILD_ARTIFACT_NAME)$(if $(BUILD_ARTIFACT_EXTENSION),.$(BUILD_ARTIFACT_EXTENSION),)

# Add inputs and outputs from these tool invocations to the build variables 

# All Target
all:
	+@$(MAKE) --no-print-directory main-build && $(MAKE) --no-print-directory post-build

# Main-build Target
main-build: rover.axf

# Tool invocations
rover.axf: $(OBJS) $(USER_OBJS) makefile $(OPTIONAL_TOOL_DEPS)
	@echo 'Building target: $@'
	@echo 'Invoking: MCU C++ Linker'
	arm-none-eabi-c++ -nostdlib -Xlinker -Map="rover.map" -Xlinker --cref -Xlinker --gc-sections -Xlinker -print-memory-usage -mcpu=cortex-m0 -mthumb -T rover_Debug.ld -o "rover.axf" $(OBJS) $(USER_OBJS) $(LIBS)
	@echo 'Finished building target: $@'
	@echo ' '

# Other Targets
clean:
	-$(RM) rover.axf
	-@echo ' '

post-build:
	-@echo 'Performing post-build steps'
	-arm-none-eabi-size "rover.axf"; # arm-none-eabi-objcopy -v -O binary "rover.axf" "rover.bin" ; # checksum -p LPC845 -d "rover.bin";
	-@echo ' '

.PHONY: all clean dependents main-build post-build

-include ../makefile.targets
