set ModuleHierarchy {[{
"Name" : "srcnn","ID" : "0","Type" : "sequential",
"SubInsts" : [
	{"Name" : "grp_conv1_tiled_fu_111","ID" : "1","Type" : "sequential",
		"SubLoops" : [
		{"Name" : "Out_loop_H_Out_loop_tile_Out_looptiled_H_out_looptiled_W","ID" : "2","Type" : "no",
		"SubInsts" : [
		{"Name" : "grp_conv1_tiled_Pipeline_kernel_loop_til_kernel_looptil_fu_185","ID" : "3","Type" : "sequential",
				"SubLoops" : [
				{"Name" : "kernel_loop_til_kernel_looptil","ID" : "4","Type" : "pipeline"},]},]},]},
	{"Name" : "grp_srcnn_Pipeline_Out_lopp_Out_loop1_out_loop2_fu_123","ID" : "5","Type" : "sequential",
		"SubLoops" : [
		{"Name" : "Out_lopp_Out_loop1_out_loop2","ID" : "6","Type" : "pipeline"},]},],
"SubLoops" : [
	{"Name" : "Out_loop1_out_loop2","ID" : "7","Type" : "no",
	"SubInsts" : [
	{"Name" : "grp_srcnn_Pipeline_in_loop2_VITIS_LOOP_33_1_VITIS_LOOP_35_2_fu_135","ID" : "8","Type" : "sequential",
			"SubLoops" : [
			{"Name" : "in_loop2_VITIS_LOOP_33_1_VITIS_LOOP_35_2","ID" : "9","Type" : "pipeline"},]},]},]
}]}