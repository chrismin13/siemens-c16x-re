// air_model_10ms_task @ 0c7d9a  (58 bytes)

/* 10 ms (0d27fa): updates prediction lead 0xE255 (0xFC190), resets 0xD05C=0xD0D8 at stall, runs
   0c8d38 (flags/pulsation), 0c87c4 (MAF lag & PI gains), 0c8eee (upstream pressure) */

void air_model_10ms_task(void)

{
  undefined2 uVar1;
  ushort uVar2;
  undefined1 uVar3;
  
  uVar3 = v_rpm_u8;
  lib_axis_set_a_u8(0x61c,0x3d,uVar3);
  uVar3 = lib_split1d_u8(400,0x3f);
  v_air_pred_lead = uVar3;
  uVar2 = v_eng_state_flags;
  if ((uVar2 & 0x100) != 0) {
    uVar1 = v_air_p_ambient;
    v_air_map_model = uVar1;
  }
  air_model_flags_10ms();
  air_maf_lag_pi_gains_10ms();
  air_upstream_pres_10ms();
  return;
}


/* ---- disassembly ----
0c7d9a  mov r12,#0x61c
0c7d9e  mov r13,#0x3d
0c7da2  movbz r14,0xe2c0
0c7da6  calls 0x0973ea
0c7daa  mov r12,#0x190
0c7dae  mov r13,#0x3f
0c7db2  calls 0x0975ec
0c7db6  movb 0xe255,RL4
0c7dba  jnb 0xfd30.0x8,0x0c7dc6
0c7dbe  mov r4,0xd0d8
0c7dc2  mov 0xd05c,r4
0c7dc6  LAB_0c7dc6: calls 0x0c8d38
0c7dca  calls 0x0c87c4
0c7dce  calls 0x0c8eee
0c7dd2  rets
*/
