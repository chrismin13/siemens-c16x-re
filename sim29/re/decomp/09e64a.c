// alt_com_kl15_init @ 09e64a  (68 bytes)

/* KL15-on init (0ddb62) for Smart Charge ALT_COM voltage controller: arms 30 ms timer 13 (0xF7EC=3)
   & pushes task 0x4F, resets ramp 0xE42A=0xF2138<<6 & 0xFD1A.10 */

void alt_com_kl15_init(void)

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
09e64a  mov r4,#0x3
09e64c  mov 0xf7ec,r4
09e650  movb RL4,#0x4f
09e654  movbz r5,0xf435
09e658  movb [r5+#0xf4d6],RL4
09e65c  movb RL4,0xf435
09e660  addb RL4,#0x1
09e662  andb RL4,#0x1f
09e666  movb 0xf435,RL4
09e66a  cmpb RL4,0xf434
09e66e  jmpr cc_NE,0x09e680
09e670  bset 0xfd96.0x8
09e672  movb RL5,0xf434
09e676  addb RL5,#0x1
09e678  andb RL5,#0x1f
09e67c  movb 0xf434,RL5
09e680  LAB_09e680: mov r4,0x2138
09e684  shl r4,#0x6
09e686  mov 0xe42a,r4
09e68a  bset 0xfd1a.0xa
09e68c  rets
*/
