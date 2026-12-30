// cam_crk_tooth_kl15_off @ 0a0cf2  (64 bytes)

/* KL15-off hook (0ddc80): saves learned intake cam edge tooth positions 0xE06B/C to NVM 0xC27B/C
   when no fault & VVT parked (0xCB58==1/4 or 0xE071==0) */

void cam_crk_tooth_kl15_off(void)

{
  short sVar1;
  undefined1 uVar2;
  char cVar3;
  ushort uVar4;
  
  uVar4 = DAT_00fd20;
  DAT_00fd20 = uVar4 & 0xfdff;
  if ((((c_ckp_limp_bypass == '\0') && (uVar4 = v_mon_flags_fd2c, (uVar4 & 0x40) == 0)) &&
      (uVar4 = DAT_00fd20, (uVar4 & 0x80) == 0)) &&
     ((sVar1 = DAT_00f962, sVar1 == 0 &&
      (((sVar1 = v_cam_ctrl_state, sVar1 == 1 || (sVar1 == 4)) ||
       (cVar3 = DAT_00e071, cVar3 == '\0')))))) {
    uVar2 = v_cam_in_tooth0;
    v_nvm_cam_in_tooth0 = uVar2;
    uVar2 = v_cam_in_tooth1;
    v_nvm_cam_in_tooth1 = uVar2;
  }
  return;
}


/* ---- disassembly ----
0a0cf2  bclr 0xfd20.0x9
0a0cf4  movb RL4,0x225e
0a0cf8  cmpb RL4,#0x0
0a0cfa  jmpr cc_NE,0x0a0d30
0a0cfc  jb 0xfd2c.0x6,0x0a0d30
0a0d00  jb 0xfd20.0x7,0x0a0d30
0a0d04  mov r4,0xf962
0a0d08  cmp r4,#0x0
0a0d0a  jmpr cc_NE,0x0a0d30
0a0d0c  mov r5,0xcb58
0a0d10  cmp r5,#0x1
0a0d12  jmpr cc_EQ,0x0a0d20
0a0d14  cmp r5,#0x4
0a0d16  jmpr cc_EQ,0x0a0d20
0a0d18  movb RL4,0xe071
0a0d1c  cmpb RL4,#0x0
0a0d1e  jmpr cc_NE,0x0a0d30
0a0d20  LAB_0a0d20: movb RL4,0xe06b
0a0d24  movb 0xc27b,RL4
0a0d28  movb RL5,0xe06c
0a0d2c  movb 0xc27c,RL5
0a0d30  LAB_0a0d30: rets
*/
