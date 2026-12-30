// sys_selftest_boot_chk @ 0ac402  (176 bytes)

/* Boot init: checks reset/RAM self-test bits 0xFD90.3/4/6 & 0xC0B6.1..4 -> 0xE111/0xCA64, arms 1 s
   timer 1 (0xF82E=1) */

void sys_selftest_boot_chk(void)

{
  ushort uVar1;
  ushort uVar2;
  byte bVar3;
  
  v_sys_selftest_stat = 0x30;
  uVar1 = DAT_00fd90;
  if ((((uVar1 & 0x40) != 0) || (uVar1 = DAT_00fd90, (uVar1 & 8) == 0)) &&
     (uVar1 = DAT_00fd90, (uVar1 & 0x10) == 0)) {
    uVar1 = DAT_00fd90;
    if ((uVar1 & 8) == 0) {
      v_sys_selftest_boot = 0x20;
    }
    else {
      v_sys_selftest_boot = 0x10;
      uVar1 = DAT_00fd90;
      if ((uVar1 & 0x40) != 0) {
        v_sys_selftest_boot = 0x30;
      }
    }
    v_sys_selftest_stat = 0x34;
  }
  uVar1 = DAT_00c0b6;
  if ((((uVar1 & 2) != 0) || (uVar2 = DAT_00c0b6, (uVar2 & 4) != 0)) ||
     (uVar2 = DAT_00c0b6, (uVar2 & 0x10) != 0)) {
    if ((uVar1 & 2) != 0) {
      bVar3 = v_sys_selftest_boot;
      v_sys_selftest_boot = bVar3 | 1;
    }
    uVar1 = DAT_00c0b6;
    if ((uVar1 & 4) != 0) {
      bVar3 = v_sys_selftest_boot;
      v_sys_selftest_boot = bVar3 | 2;
    }
    uVar1 = DAT_00c0b6;
    if ((uVar1 & 0x10) != 0) {
      bVar3 = v_sys_selftest_boot;
      v_sys_selftest_boot = bVar3 | 4;
    }
    uVar1 = v_sys_selftest_stat;
    v_sys_selftest_stat = uVar1 | 1;
  }
  uVar1 = DAT_00c0b6;
  if ((uVar1 & 8) != 0) {
    bVar3 = v_sys_selftest_boot;
    v_sys_selftest_boot = bVar3 | 8;
    uVar1 = v_sys_selftest_stat;
    v_sys_selftest_stat = uVar1 | 2;
  }
  DAT_00f82e = 1;
  return;
}


/* ---- disassembly ----
0ac402  mov r4,#0x30
0ac406  mov 0xca64,r4
0ac40a  jb 0xfd90.0x6,0x0ac412
0ac40e  jb 0xfd90.0x3,0x0ac440
0ac412  LAB_0ac412: jb 0xfd90.0x4,0x0ac440
0ac416  jnb 0xfd90.0x3,0x0ac430
0ac41a  movb RL4,#0x10
0ac41e  movb 0xe111,RL4
0ac422  jnb 0xfd90.0x6,0x0ac438
0ac426  movb RL5,#0x30
0ac42a  movb 0xe111,RL5
0ac42e  jmpr cc_UC,0x0ac438
0ac430  LAB_0ac430: movb RL4,#0x20
0ac434  movb 0xe111,RL4
0ac438  LAB_0ac438: mov r4,#0x34
0ac43c  mov 0xca64,r4
0ac440  LAB_0ac440: mov r12,0xc0b6
0ac444  and r12,#0x2
0ac446  cmp r12,#0x0
0ac448  jmpr cc_NE,0x0ac460
0ac44a  mov r4,0xc0b6
0ac44e  and r4,#0x4
0ac450  cmp r4,#0x0
0ac452  jmpr cc_NE,0x0ac460
0ac454  mov r4,0xc0b6
0ac458  and r4,#0x10
0ac45c  cmp r4,#0x0
0ac45e  jmpr cc_EQ,0x0ac492
0ac460  LAB_0ac460: cmp r12,#0x0
0ac462  jmpr cc_EQ,0x0ac46a
0ac464  movb RL4,#0x1
0ac466  orb 0xe111,RL4
0ac46a  LAB_0ac46a: mov r4,0xc0b6
0ac46e  and r4,#0x4
0ac470  cmp r4,#0x0
0ac472  jmpr cc_EQ,0x0ac47a
0ac474  movb RL4,#0x2
0ac476  orb 0xe111,RL4
0ac47a  LAB_0ac47a: mov r4,0xc0b6
0ac47e  and r4,#0x10
0ac482  cmp r4,#0x0
0ac484  jmpr cc_EQ,0x0ac48c
0ac486  movb RL4,#0x4
0ac488  orb 0xe111,RL4
0ac48c  LAB_0ac48c: mov r4,#0x1
0ac48e  or 0xca64,r4
0ac492  LAB_0ac492: mov r4,0xc0b6
0ac496  and r4,#0x8
0ac49a  cmp r4,#0x0
0ac49c  jmpr cc_EQ,0x0ac4aa
0ac49e  movb RL4,#0x8
0ac4a0  orb 0xe111,RL4
0ac4a4  mov r4,#0x2
0ac4a6  or 0xca64,r4
0ac4aa  LAB_0ac4aa: mov r4,#0x1
0ac4ac  mov 0xf82e,r4
0ac4b0  rets
*/
