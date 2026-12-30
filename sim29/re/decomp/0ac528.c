// sys_selftest_dtc_task @ 0ac528  (146 bytes)

/* Task 0x35 (Q2): evaluates ROM/RAM/cal checksum pass flags 0xC088 (bits 10,5,0) & boot status
   0xCA64 -> reports DTC 0x19 (P0604/P0603/P0605/P0606) via 0ae4fc */

void sys_selftest_dtc_task(void)

{
  ushort uVar1;
  undefined2 uVar2;
  byte bVar3;
  ushort uVar4;
  
  v_sys_selftest_chk = 7;
  uVar1 = v_crc_flags;
  if ((uVar1 & 0x400) == 0) {
    v_sys_selftest_chk = 0xf;
  }
  uVar1 = v_crc_flags;
  if ((uVar1 & 0x20) == 0) {
    bVar3 = v_sys_selftest_chk;
    v_sys_selftest_chk = bVar3 | 0x10;
  }
  uVar1 = v_crc_flags;
  if (((uVar1 & 1) == 0) && (uVar1 = DAT_00fd96, (uVar1 & 0x200) == 0)) {
    bVar3 = v_sys_selftest_chk;
    v_sys_selftest_chk = bVar3 | 0x20;
  }
  bVar3 = v_sys_selftest_chk;
  if ((bVar3 & 0x38) == 0) {
    uVar1 = v_sys_selftest_stat;
    if ((uVar1 & 4) == 0) {
      uVar1 = v_sys_selftest_stat;
      if ((uVar1 & 3) != 0) {
        uVar1 = v_sys_selftest_stat;
        v_sys_selftest_stat = uVar1 | 0x43;
      }
    }
    else {
      uVar1 = v_sys_selftest_stat;
      v_sys_selftest_stat = uVar1 | 0x44;
    }
  }
  else {
    uVar1 = v_sys_selftest_stat;
    v_sys_selftest_stat = uVar1 | 0x48;
  }
  uVar2 = v_sys_selftest_stat;
  obd_fault_report_imm(0x19,uVar2,1);
  uVar2 = v_thst_fpump_flags;
  uVar4 = PSW;
  uVar1 = v_thst_fpump_flags;
  v_thst_fpump_flags = uVar1 & 0xfeff | ((uVar4 & 0x40) >> 6) << 8;
  return;
}


/* ---- disassembly ----
0ac528  movb RL4,#0x7
0ac52a  movb 0xe112,RL4
0ac52e  mov r4,0xc088
0ac532  and r4,#0x400
0ac536  cmp r4,#0x0
0ac538  jmpr cc_NE,0x0ac540
0ac53a  movb RL4,#0xf
0ac53c  movb 0xe112,RL4
0ac540  LAB_0ac540: mov r4,0xc088
0ac544  and r4,#0x20
0ac548  cmp r4,#0x0
0ac54a  jmpr cc_NE,0x0ac554
0ac54c  movb RL4,#0x10
0ac550  orb 0xe112,RL4
0ac554  LAB_0ac554: mov r4,0xc088
0ac558  and r4,#0x1
0ac55a  cmp r4,#0x0
0ac55c  jmpr cc_NE,0x0ac56a
0ac55e  jb 0xfd96.0x9,0x0ac56a
0ac562  movb RL4,#0x20
0ac566  orb 0xe112,RL4
0ac56a  LAB_0ac56a: movbz r4,0xe112
0ac56e  and r4,#0x38
0ac572  cmp r4,#0x0
0ac574  jmpr cc_EQ,0x0ac580
0ac576  mov r4,#0x48
0ac57a  or 0xca64,r4
0ac57e  jmpr cc_UC,0x0ac5a6
0ac580  LAB_0ac580: mov r4,0xca64
0ac584  and r4,#0x4
0ac586  cmp r4,#0x0
0ac588  jmpr cc_EQ,0x0ac594
0ac58a  mov r4,#0x44
0ac58e  or 0xca64,r4
0ac592  jmpr cc_UC,0x0ac5a6
0ac594  LAB_0ac594: mov r4,0xca64
0ac598  and r4,#0x3
0ac59a  cmp r4,#0x0
0ac59c  jmpr cc_EQ,0x0ac5a6
0ac59e  mov r4,#0x43
0ac5a2  or 0xca64,r4
0ac5a6  LAB_0ac5a6: mov r12,#0x19
0ac5aa  mov r13,0xca64
0ac5ae  mov r14,#0x1
0ac5b0  calls 0x0ae4fc
0ac5b4  bmov 0xfd2e.0x8,0xff10.0x6
0ac5b8  rets
*/
