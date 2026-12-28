// FUN_0a76ce @ 0a76ce  (112 bytes)

/* WARNING: Removing unreachable block (ram,0x0a76f8) */

void FUN_0a76ce(void)

{
  DAT_00f9c8 = 0x16;
  DAT_00f9ca = 0;
  FUN_0e5ac2((short)&DAT_00f9c8);
  DAT_00f9ca = 0;
  FUN_0e5d58(0);
  FUN_0e5d58(4);
  FUN_0e5d58(7);
  FUN_0e5d58(0xe);
  DAT_00f9c8 = 0x17;
  FUN_0e5ac2((short)&DAT_00f9c8);
  DAT_00f9c8 = 0x16;
  DAT_00f9ca = 1;
  FUN_0e5ac2((short)&DAT_00f9c8);
  return;
}


/* ---- disassembly ----
0a76ce  mov [-r0],r9
0a76d0  mov [-r0],r8
0a76d2  movb RL4,#0x16
0a76d6  movb 0xf9c8,RL4
0a76da  movb 0xf9ca,0xff1c
0a76de  mov r12,#0xf9c8
0a76e2  calls 0x0e5ac2
0a76e6  mov r8,#0xf9ca
0a76ea  mov r9,#0x0
0a76ec  LAB_0a76ec: movb RL4,#0x0
0a76ee  mov r5,r8
0a76f0  add r8,#0x1
0a76f2  movb [r5],RL4
0a76f4  add r9,#0x1
0a76f6  cmp r9,#0x1
0a76f8  jmpr cc_C,0x0a76ec
0a76fa  mov r12,#0x0
0a76fc  calls 0x0e5d58
0a7700  mov r12,#0x4
0a7702  calls 0x0e5d58
0a7706  mov r12,#0x7
0a7708  calls 0x0e5d58
0a770c  mov r12,#0xe
0a770e  calls 0x0e5d58
0a7712  movb RL4,#0x17
0a7716  movb 0xf9c8,RL4
0a771a  mov r12,#0xf9c8
0a771e  calls 0x0e5ac2
0a7722  movb RL4,#0x16
0a7726  movb 0xf9c8,RL4
0a772a  movb RL5,#0x1
0a772c  movb 0xf9ca,RL5
0a7730  mov r12,#0xf9c8
0a7734  calls 0x0e5ac2
0a7738  mov r8,[r0+]
0a773a  mov r9,[r0+]
0a773c  ret
*/
