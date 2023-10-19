set SynModuleInfo {
  {SRCNAME conv1_tiled_Pipeline_kernel_loop_til_kernel_looptil MODELNAME conv1_tiled_Pipeline_kernel_loop_til_kernel_looptil RTLNAME srcnn_conv1_tiled_Pipeline_kernel_loop_til_kernel_looptil
    SUBMODULES {
      {MODELNAME srcnn_flow_control_loop_pipe_sequential_init RTLNAME srcnn_flow_control_loop_pipe_sequential_init BINDTYPE interface TYPE internal_upc_flow_control INSTNAME srcnn_flow_control_loop_pipe_sequential_init_U}
    }
  }
  {SRCNAME conv1_tiled MODELNAME conv1_tiled RTLNAME srcnn_conv1_tiled}
  {SRCNAME srcnn_Pipeline_Out_lopp_Out_loop1_out_loop2 MODELNAME srcnn_Pipeline_Out_lopp_Out_loop1_out_loop2 RTLNAME srcnn_srcnn_Pipeline_Out_lopp_Out_loop1_out_loop2}
  {SRCNAME srcnn_Pipeline_in_loop2_VITIS_LOOP_33_1_VITIS_LOOP_35_2 MODELNAME srcnn_Pipeline_in_loop2_VITIS_LOOP_33_1_VITIS_LOOP_35_2 RTLNAME srcnn_srcnn_Pipeline_in_loop2_VITIS_LOOP_33_1_VITIS_LOOP_35_2}
  {SRCNAME srcnn MODELNAME srcnn RTLNAME srcnn IS_TOP 1
    SUBMODULES {
      {MODELNAME srcnn_fadd_32ns_32ns_32_4_full_dsp_1 RTLNAME srcnn_fadd_32ns_32ns_32_4_full_dsp_1 BINDTYPE op TYPE fadd IMPL fulldsp LATENCY 3 ALLOW_PRAGMA 1}
      {MODELNAME srcnn_fmul_32ns_32ns_32_3_max_dsp_1 RTLNAME srcnn_fmul_32ns_32ns_32_3_max_dsp_1 BINDTYPE op TYPE fmul IMPL maxdsp LATENCY 2 ALLOW_PRAGMA 1}
      {MODELNAME srcnn_fcmp_32ns_32ns_1_2_no_dsp_1 RTLNAME srcnn_fcmp_32ns_32ns_1_2_no_dsp_1 BINDTYPE op TYPE fcmp IMPL auto LATENCY 1 ALLOW_PRAGMA 1}
      {MODELNAME srcnn_conv1_output_RAM_AUTO_1R1W RTLNAME srcnn_conv1_output_RAM_AUTO_1R1W BINDTYPE storage TYPE ram IMPL auto LATENCY 2 ALLOW_PRAGMA 1}
      {MODELNAME srcnn_conv2_output_RAM_AUTO_1R1W RTLNAME srcnn_conv2_output_RAM_AUTO_1R1W BINDTYPE storage TYPE ram IMPL auto LATENCY 2 ALLOW_PRAGMA 1}
    }
  }
}
