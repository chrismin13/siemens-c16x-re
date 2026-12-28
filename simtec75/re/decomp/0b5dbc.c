// misf_warmup_blend @ 0b5dbc  (228 bytes)

/* CORRECTS cool_warmup_aux in 06_0b2.tsv: called by 0ce772 (10 ms); consumes 0xCF60 from 0a9e84 ->
   0xC803 -> 0xD1D4 (rate-limited, read by 0d4786, 0d5f32, 0d688e fuel/spark blends); latches
   FD42.13 off immediately in SA58300A because 70371=0 (-48 C) */

void misf_warmup_blend(void)

{
  ushort uVar1;
  
  if ((v_drv_flags2 & 0x2000) == 0) {
    if (c_misf_wb_ect_max < v_ect) {
      v_drv_flags2 = v_drv_flags2 | 0x2000;
    }
    if (((((v_drv_flags2 & 0x2000) == 0) && (v_rpm32 < c_misf_wb_rpm32_max)) &&
        ((v_eng_flags2 & 0x2000) != 0)) && (c_misf_wb_rt_min < v_run_time_100ms)) {
      v_drv_flags2 = v_drv_flags2 | 0x4200;
      lib_axis_set_a_u16(0x16e8,0x1c,v_misf_rough_blend + -0x8000);
      DAT_00c803 = lib_split1d_u8(0x1c76,0x1d);
    }
    else {
      v_drv_flags2 = v_drv_flags2 & 0xbdff;
    }
    if ((c_misf_wb_rt_min < v_run_time_100ms) && (v_run_time_100ms < c_misf_wb_rt_max)) {
      v_drv_flags2 = v_drv_flags2 | 0x1000;
    }
    else {
      v_drv_flags2 = v_drv_flags2 & 0xefff;
    }
    if ((v_drv_flags2 & 0x2000) == 0) {
      lib_axis_set_a_u8(0xfb7,0x1c,v_ect);
      uVar1 = lib_split1d_u8(0x1d66,0x1d);
      v_misf_warmup_blend =
           lib_ratelim_dn_u16((uVar1 & 0xff) * (ushort)DAT_00c803,v_misf_warmup_blend,
                              c_misf_wb_ratelim_dn);
    }
    else {
      DAT_00c803 = 0;
      v_misf_warmup_blend = 0;
    }
    if (c_misf_wb_thr < DAT_00c803) {
      v_drv_flags2 = v_drv_flags2 | 0x800;
    }
  }
  return;
}


/* ---- disassembly ----
0b5dbc  jnb 0xfd42.0xd,0x0b5dc4
0b5dc0  jmpa cc_UC,0x0b5e9e
0b5dc4  LAB_0b5dc4: movb RL1,0xcb55
0b5dc8  extp 0x1c, #0x1
0b5dcc  cmpb RL1,0x371
0b5dd0  jmpr cc_ULE,0x0b5dd4
0b5dd2  bset 0xfd42.0xd
0b5dd4  LAB_0b5dd4: jb 0xfd42.0xd,0x0b5e22
0b5dd8  movb RL1,0xcada
0b5ddc  extp 0x1c, #0x1
0b5de0  cmpb RL1,0x271
0b5de4  jmpr cc_NC,0x0b5e22
0b5de6  jnb 0xfdc2.0xd,0x0b5e22
0b5dea  mov r12,0xe742
0b5dee  extp 0x1c, #0x1
0b5df2  cmp r12,0x6f2
0b5df6  jmpr cc_ULE,0x0b5e22
0b5df8  bset 0xfd42.0x9
0b5dfa  bset 0xfd42.0xe
0b5dfc  mov r12,#0x16e8
0b5e00  mov r13,#0x1c
0b5e04  mov r14,0xcf60
0b5e08  add r14,#0x8000
0b5e0c  calls 0x0a30b6
0b5e10  mov r12,#0x1c76
0b5e14  mov r13,#0x1d
0b5e18  calls 0x0a3168
0b5e1c  movb 0xc803,RL4
0b5e20  jmpr cc_UC,0x0b5e26
0b5e22  LAB_0b5e22: bclr 0xfd42.0x9
0b5e24  bclr 0xfd42.0xe
0b5e26  LAB_0b5e26: mov r12,0xe742
0b5e2a  extp 0x1c, #0x1
0b5e2e  cmp r12,0x6f2
0b5e32  jmpr cc_ULE,0x0b5e42
0b5e34  extp 0x1c, #0x1
0b5e38  cmp r12,0x6f0
0b5e3c  jmpr cc_NC,0x0b5e42
0b5e3e  bset 0xfd42.0xc
0b5e40  jmpr cc_UC,0x0b5e44
0b5e42  LAB_0b5e42: bclr 0xfd42.0xc
0b5e44  LAB_0b5e44: jb 0xfd42.0xd,0x0b5e86
0b5e48  mov r12,#0xfb7
0b5e4c  mov r13,#0x1c
0b5e50  movbz r14,0xcb55
0b5e54  calls 0x0a3002
0b5e58  mov r12,#0x1d66
0b5e5c  mov r13,#0x1d
0b5e60  calls 0x0a3168
0b5e64  movbz r12,RL4
0b5e66  movbz r13,0xc803
0b5e6a  mul r12,r13
0b5e6c  mov r12,0xfe0e
0b5e70  mov r13,0xd1d4
0b5e74  extp 0x1c, #0x1
0b5e78  mov r14,0x5f4
0b5e7c  calls 0x0a479e
0b5e80  mov 0xd1d4,r4
0b5e84  jmpr cc_UC,0x0b5e8e
0b5e86  LAB_0b5e86: movb 0xc803,0xff1c
0b5e8a  mov 0xd1d4,0xff1c
0b5e8e  LAB_0b5e8e: movb RL1,0xc803
0b5e92  extp 0x1c, #0x1
0b5e96  cmpb RL1,0x182
0b5e9a  jmpr cc_ULE,0x0b5e9e
0b5e9c  bset 0xfd42.0xb
0b5e9e  LAB_0b5e9e: rets
*/
