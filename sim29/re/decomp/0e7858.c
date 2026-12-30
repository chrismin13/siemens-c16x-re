// sys_wdm_answer_idx @ 0e7858  (38 bytes)

/* Looks up 16-bit WDM question word R12 in 10-entry table at cal 0xF57BC (page 0x3D); returns index
   0..9 or 0xFF (S75 09a3da) */

ushort sys_wdm_answer_idx(short param_1)

{
  short sVar1;
  ushort uVar2;
  
  uVar2 = 0;
  do {
    sVar1 = uVar2 * 2;
    if (param_1 == *(short *)((uint3)((short)&c_ac_press_adc_max + sVar1 & 0x3fff) + 0xf4000)) {
      return uVar2;
    }
    uVar2 = uVar2 + 1;
  } while (uVar2 < 10);
  return CONCAT11((char)((ushort)sVar1 >> 8),0xff);
}


/* ---- disassembly ----
0e7858  mov r13,#0x0
0e785a  LAB_0e785a: mov r4,r13
0e785c  shl r4,#0x1
0e785e  extp 0x3d, #0x2
0e7862  mov r5,[r4+#0x17bc]
0e7866  nop
0e7868  cmp r12,r5
0e786a  jmpr cc_NE,0x0e7870
0e786c  mov r4,r13
0e786e  rets
0e7870  LAB_0e7870: add r13,#0x1
0e7872  cmp r13,#0xa
0e7876  jmpr cc_C,0x0e785a
0e7878  movb RL4,#0xff
0e787c  rets
*/
