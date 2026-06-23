################################################################################
# Automatically-generated file. Do not edit!
################################################################################

SHELL = cmd.exe

# Each subdirectory must supply rules for building sources it contributes
01_ApplicationLayer/Sensor/GlobalHeader/Source/GlobalHeader\ .obj: ../01_ApplicationLayer/Sensor/GlobalHeader/Source/GlobalHeader\ .c $(GEN_OPTS) | $(GEN_FILES) $(GEN_MISC_FILES)
	@echo 'C2000 Compiler: "$<"'
	"C:/ti/ccs2050/ccs/tools/compiler/ti-cgt-c2000_25.11.0.LTS/bin/cl2000" --cmd_file="ccsIncludes.opt"  -v28 -ml -mt --cla_support=cla2 --float_support=fpu32 --tmu_support=tmu1 --vcu_support=vcrc -Ooff --define=DEBUG --define=_FLASH --diag_suppress=10063 --diag_warning=225 --diag_wrap=off --display_error_number --gen_func_subsections=on --abi=eabi --preproc_with_compile --preproc_dependency="01_ApplicationLayer/Sensor/GlobalHeader/Source/GlobalHeader .d_raw" --include_path="C:/Users/prath/OneDrive/Desktop/IVCU_Gen2/CPU1_FLASH/syscfg" --obj_directory="01_ApplicationLayer/Sensor/GlobalHeader/Source" $(GEN_OPTS__FLAG) "$<"
	@echo ' '


