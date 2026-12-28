// sys_boot_check_aa @ 0aff9c  (28 bytes)

/* CCP: checks the key for calibration access. The key itself is ignored; returns 1 only if 0xF449 =
   0xAA and 0xF3A0.12 is clear (0a8ca8 at 0a93b8) */

undefined2 sys_boot_check_aa(void)

{
  undefined2 uVar1;
  
  if ((DAT_00f449 == -0x56) && ((DAT_00f3a0 & 0x1000) == 0)) {
    uVar1 = 1;
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}


/* ---- disassembly ----
0aff9c  movb RL1,0xf449
0affa0  cmpb RL1,#0xaa
0affa4  jmpr cc_NE,0x0affb2
0affa6  mov r12,0xf3a0
0affaa  jb r12.0xc,0x0affb2
0affae  mov r12,#0x1
0affb0  jmpr cc_UC,0x0affb4
0affb2  LAB_0affb2: mov r12,#0x0
0affb4  LAB_0affb4: mov r4,r12
0affb6  rets
*/
