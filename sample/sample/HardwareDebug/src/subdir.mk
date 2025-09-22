################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables
C_SRCS += \
../src/mtu_3phase_pwm.c 

COMPILER_OBJS += \
src/mtu_3phase_pwm.obj 

C_DEPS += \
src/mtu_3phase_pwm.d 

# Each subdirectory must supply rules for building sources it contributes
src/%.obj: ../src/%.c 
	@echo 'Scanning and building file: $<'
	@echo 'Invoking: Scanner and Compiler'
	ccrx -MM -MP -output=dep="$(@:%.obj=%.d)"  -MT="$(@:%.d=%.obj)"  -MT="$(@:%.obj=%.d)" -isa=rxv1 -nofpu -include="C:\PROGRA~2\Renesas\RX\2_8_0\include","C:\WorkSpace\rx210\sample\generate" -lang=c -nomessage -debug -listfile="$(@:%.obj=%.lst)" -nologo  "$<"
	ccrx -isa=rxv1 -nofpu -include="C:\PROGRA~2\Renesas\RX\2_8_0\include","C:\WorkSpace\rx210\sample\generate" -lang=c -nomessage -output=obj -obj_path="src" -debug -listfile="$(@:%.obj=%.lst)" -nologo "$<"
	@echo 'Finished Scanning and building: $<'
	@echo.

