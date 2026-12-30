// lam_o2_up_run_init @ 0c75be  (64 bytes)

/* Start-to-run init (0dde06): loads start-ECT O2 readiness delays (0x9342A -> timer 7 0xF814,
   0x93432 -> 0xD042 + timer 5 0xF810) */

void lam_o2_up_run_init(void)

{
  undefined1 uVar1;
  ushort uVar2;
  undefined2 uVar3;
  
  uVar1 = v_ect_at_start;
  uVar2 = lib_step1d_u8_x8(0x742a,uVar1);
  DAT_00f814 = (uVar2 & 0xff) * 3;
  uVar2 = v_lam_flags_b;
  v_lam_flags_b = uVar2 & 0xfbff;
  DAT_00f810 = 1;
  uVar1 = v_ect_at_start;
  uVar3 = lib_step1d_u16_x8(0x7432,uVar1);
  DAT_00d042 = uVar3;
  uVar2 = v_lam_flags_b;
  v_lam_flags_b = uVar2 & 0xf7ff;
  uVar2 = v_lam_sw_flags;
  v_lam_sw_flags = uVar2 & 0xfeff;
  uVar2 = v_lam_sw_flags;
  v_lam_sw_flags = uVar2 & 0xf7ff;
  uVar2 = DAT_00ceaa;
  DAT_00ceaa = uVar2 & 0xf6ff;
  return;
}


/* ---- disassembly ----
0c75be  mov r12,#0x742a
0c75c2  movbz r13,0xe310
0c75c6  calls 0x09836c
0c75ca  movbz r4,RL4
0c75cc  mov r5,r4
0c75ce  shl r5,#0x2
0c75d0  sub r5,r4
0c75d2  mov 0xf814,r5
0c75d6  bclr 0xfd4c.0xa
0c75d8  mov r4,#0x1
0c75da  mov 0xf810,r4
0c75de  mov r12,#0x7432
0c75e2  movbz r13,0xe310
0c75e6  calls 0x098332
0c75ea  mov 0xd042,r4
0c75ee  bclr 0xfd4c.0xb
0c75f0  bclr 0xfdb2.0x8
0c75f2  bclr 0xfdb2.0xb
0c75f4  mov r5,#0xf6ff
0c75f8  and 0xceaa,r5
0c75fc  rets
*/
