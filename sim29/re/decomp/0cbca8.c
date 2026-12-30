// misf_prep_boot_init @ 0cbca8  (52 bytes)

/* Boot init (0dd90c): resets misfire prep state (0cc58e), clears 0xFD58.0..3/.6, 0xFD56.15,
   0xD17C/86, arms 50 ms timer 0xF7FA=5, syncs DTC 0x30 flag 0xFD58.9 */

void misf_prep_boot_init(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  
  misf_prep_state_reset();
  uVar1 = v_mon_enable_flags;
  v_mon_enable_flags = uVar1 & 0xfffe;
  uVar1 = v_mon_enable_flags;
  v_mon_enable_flags = uVar1 & 0xfffd;
  uVar1 = v_mon_enable_flags;
  v_mon_enable_flags = uVar1 & 0xfffb;
  uVar1 = v_mon_enable_flags;
  v_mon_enable_flags = uVar1 & 0xfff7;
  DAT_00d17c = 0;
  v_tmr_10ms_10_misf = 5;
  uVar1 = v_misf_flags_b;
  v_misf_flags_b = uVar1 & 0x7fff;
  DAT_00d186 = 0;
  uVar1 = v_mon_enable_flags;
  v_mon_enable_flags = uVar1 & 0xffbf;
  uVar2 = PSW;
  uVar1 = PSW;
  uVar3 = PSW;
  PSW = uVar3 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
  uVar2 = v_mon_enable_flags;
  uVar3 = PSW;
  uVar1 = v_mon_enable_flags;
  v_mon_enable_flags = uVar1 & 0xfdff | ((uVar3 & 0x40) >> 6) << 9;
  return;
}


/* ---- disassembly ----
0cbca8  calla cc_UC,0x0cc58e
0cbcac  bclr 0xfd58.0x0
0cbcae  bclr 0xfd58.0x1
0cbcb0  bclr 0xfd58.0x2
0cbcb2  bclr 0xfd58.0x3
0cbcb4  mov 0xd17c,0xff1c
0cbcb8  mov r4,#0x5
0cbcba  mov 0xf7fa,r4
0cbcbe  bclr 0xfd56.0xf
0cbcc0  mov 0xd186,0xff1c
0cbcc4  bclr 0xfd58.0x6
0cbcc6  mov r5,0x64fc
0cbcca  mov r2,[r5]
0cbccc  shr r2,#0x6
0cbcce  and r2,#0x1
0cbcd0  cmp r2,#0x0
0cbcd2  bmovn 0xff10.0x6,0xff10.0x3
0cbcd6  bmov 0xfd58.0x9,0xff10.0x6
0cbcda  rets
*/
