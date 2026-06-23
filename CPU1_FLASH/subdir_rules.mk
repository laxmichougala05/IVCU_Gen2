################################################################################
# Automatically-generated file. Do not edit!
################################################################################

SHELL = cmd.exe

# Each subdirectory must supply rules for building sources it contributes
build-612097538: ../c2000.syscfg
	@echo 'Building file: "$<"'
	@echo 'Invoking: SysConfig'
	"C:/ti/ccs2040/ccs/utils/sysconfig_1.26.0/sysconfig_cli.bat" -s "C:/ti/C2000Ware_26_01_00_00/.metadata/sdk.json" -d "F28P55x" -p "128PDT" -r "F28P55x_128PDT" --script "D:/sandbox/IVCU_1/c2000.syscfg" -o "syscfg" --compiler ccs
	@echo 'Finished building: "$<"'
	@echo ' '

syscfg/board.c: build-612097538 ../c2000.syscfg
syscfg/board.h: build-612097538
syscfg/board.cmd.genlibs: build-612097538
syscfg/board.opt: build-612097538
syscfg/board.json: build-612097538
syscfg/pinmux.csv: build-612097538
syscfg/c2000ware_libraries.cmd.genlibs: build-612097538
syscfg/c2000ware_libraries.opt: build-612097538
syscfg/c2000ware_libraries.c: build-612097538
syscfg/c2000ware_libraries.h: build-612097538
syscfg/clocktree.h: build-612097538
syscfg: build-612097538

syscfg/%.obj: ./syscfg/%.c $(GEN_OPTS) | $(GEN_FILES) $(GEN_MISC_FILES)
	@echo 'Building file: "$<"'
	@echo 'Invoking: C2000 Compiler'
	"C:/ti/ccs2040/ccs/tools/compiler/ti-cgt-c2000_22.6.3.LTS/bin/cl2000" -v28 -ml -mt --cla_support=cla2 --float_support=fpu32 --tmu_support=tmu1 --vcu_support=vcrc -Ooff --include_path="D:/sandbox/IVCU_1" --include_path="C:/ti/C2000Ware_26_01_00_00" --include_path="D:/sandbox/IVCU_1/device" --include_path="C:/ti/C2000Ware_26_01_00_00/driverlib/f28p55x/driverlib/" --include_path="C:/ti/ccs2040/ccs/tools/compiler/ti-cgt-c2000_22.6.3.LTS/include" --include_path="D:/sandbox/IVCU_1/06_UtilityLibrary/StdT" --include_path="D:/sandbox/IVCU_1/06_UtilityLibrary/MovingWindow/Header" --include_path="D:/sandbox/IVCU_1/06_UtilityLibrary/LookUpTable/Header" --include_path="D:/sandbox/IVCU_1/06_UtilityLibrary/Library/device" --include_path="D:/sandbox/IVCU_1/05_ComplexDrivers/PWM/Header" --include_path="D:/sandbox/IVCU_1/05_ComplexDrivers/CpuTimer1/Header" --include_path="D:/sandbox/IVCU_1/05_ComplexDrivers/CpuTimer/Header" --include_path="D:/sandbox/IVCU_1/04_McuAbstractionLayer/IoDrv/Port/Header" --include_path="D:/sandbox/IVCU_1/04_McuAbstractionLayer/IoDrv/Dio/Header" --include_path="D:/sandbox/IVCU_1/04_McuAbstractionLayer/IoDrv/Adc/Header" --include_path="D:/sandbox/IVCU_1/04_McuAbstractionLayer/ComDrv/SPi/Header" --include_path="D:/sandbox/IVCU_1/04_McuAbstractionLayer/ComDrv/SCI/Header" --include_path="D:/sandbox/IVCU_1/04_McuAbstractionLayer/ComDrv/Can_Decode/Source" --include_path="D:/sandbox/IVCU_1/04_McuAbstractionLayer/ComDrv/Can_Config/Header" --include_path="D:/sandbox/IVCU_1/04_McuAbstractionLayer/ComDrv/Can/Header" --include_path="D:/sandbox/IVCU_1/03_HwAbstractionLayer/IoHwAb/IoHwDio/Header" --include_path="D:/sandbox/IVCU_1/03_HwAbstractionLayer/IoHwAb/IoHwAna/Header" --include_path="D:/sandbox/IVCU_1/02_ServiceLayer/SysSrv/SchM/Header" --include_path="D:/sandbox/IVCU_1/02_ServiceLayer/SysSrv/Os/Linker" --include_path="D:/sandbox/IVCU_1/02_ServiceLayer/SysSrv/NVM" --include_path="D:/sandbox/IVCU_1/02_ServiceLayer/SysSrv/EcuM/Header" --include_path="D:/sandbox/IVCU_1/01_ApplicationLayer/Sensor/GlobalHeader/Header" --include_path="D:/sandbox/IVCU_1/01_ApplicationLayer/Sensor/DcVolt/Header" --include_path="D:/sandbox/IVCU_1/01_ApplicationLayer/Monitoring/DcVoltMon/Header" --include_path="D:/sandbox/IVCU_1/04_McuAbstractionLayer/ComDrv/Can_Decode/Header" --include_path="C:/ti/C2000Ware_26_01_00_00/libraries/flash_api/f28p55x/include/FlashAPI" --include_path="C:/ti/C2000Ware_26_01_00_00/driverlib/f28p55x/examples/flash" --include_path="C:/ti/C2000Ware_26_01_00_00/driverlib/f28p55x/examples/flash/flash_programming_f28p55x.h" --include_path="D:/sandbox/IVCU_1/02_ServiceLayer/SysSrv/Os/StartUp" --define=DEBUG --define=_FLASH --diag_suppress=10063 --diag_warning=225 --diag_wrap=off --display_error_number --gen_func_subsections=on --abi=eabi --preproc_with_compile --preproc_dependency="syscfg/$(basename $(<F)).d_raw" --include_path="D:/sandbox/IVCU_1/CPU1_FLASH/syscfg" --obj_directory="syscfg" $(GEN_OPTS__FLAG) "$<"
	@echo 'Finished building: "$<"'
	@echo ' '


