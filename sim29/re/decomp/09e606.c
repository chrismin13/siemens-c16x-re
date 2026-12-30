// alt_com_boot_init @ 09e606  (68 bytes)

/* Boot init (0dd90c) for Smart Charge ALT_COM voltage controller: arms 10 ms timer 13 (0xF7EC=3 ->
   30 ms) & pushes task 0x4F (09e68e), sets ramp 0xE42A=0xF2138<<6 & inhibit 0xFD1A.10 */

void alt_com_boot_init(void)

{
  ushort uVar1;
  
  DAT_00f7ec = 3;
  *(undefined1 *)((uint3)DAT_00f435 + 0xf4d6) = 0x4f;
  DAT_00f435 = DAT_00f435 + 1 & 0x1f;
  if (DAT_00f435 == v_sched_q3_head) {
    uVar1 = DAT_00fd96;
    DAT_00fd96 = uVar1 | 0x100;
    v_sched_q3_head = v_sched_q3_head + 1 & 0x1f;
  }
  v_alt_com_ramp_acc = c_alt_volt_ramp_start << 6;
  uVar1 = v_alt_ctrl_flags;
  v_alt_ctrl_flags = uVar1 | 0x400;
  return;
}


/* ---- disassembly ----
09e606  mov r4,#0x3
09e608  mov 0xf7ec,r4
09e60c  movb RL4,#0x4f
09e610  movbz r5,0xf435
09e614  movb [r5+#0xf4d6],RL4
09e618  movb RL4,0xf435
09e61c  addb RL4,#0x1
09e61e  andb RL4,#0x1f
09e622  movb 0xf435,RL4
09e626  cmpb RL4,0xf434
09e62a  jmpr cc_NE,0x09e63c
09e62c  bset 0xfd96.0x8
09e62e  movb RL5,0xf434
09e632  addb RL5,#0x1
09e634  andb RL5,#0x1f
09e638  movb 0xf434,RL5
09e63c  LAB_09e63c: mov r4,0x2138
09e640  shl r4,#0x6
09e642  mov 0xe42a,r4
09e646  bset 0xfd1a.0xa
09e648  rets
*/
