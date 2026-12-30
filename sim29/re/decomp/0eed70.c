// drv_trap6e_app_timeout @ 0eed70  (44 bytes)

/* vec 0x6E TRAP 0x6E (bank 0xFC32): 8.0 ms (3000 T8 ticks) timeout for APP1 PWM input (CC28),
   called from 1 ms tick; sets 0xFD94.7/8/9 */

void drv_trap6e_app_timeout(void)

{
  short sVar1;
  short sVar2;
  ushort uVar3;
  undefined2 uVar4;
  
  uVar4 = PSW;
  PSW = 0x8800;
  sVar1 = T8;
  sVar2 = DAT_00f78e;
  if (3000 < (ushort)(sVar1 - sVar2)) {
    uVar3 = DAT_00fd94;
    DAT_00fd94 = uVar3 | 0x80;
    uVar3 = DAT_00fd94;
    DAT_00fd94 = uVar3 | 0x100;
    uVar3 = DAT_00fd94;
    DAT_00fd94 = uVar3 | 0x200;
    uVar3 = CC0IC;
    CC0IC = uVar3 & 0xff7f;
    uVar3 = CCM7;
    CCM7 = uVar3 & 0xfffd | 7;
  }
  PSW = *(undefined2 *)((sVar1 - sVar2) + 2);
  uVar4 = PSW;
  uVar4 = PSW;
  uVar4 = PSW;
  return;
}


/* ---- disassembly ----
0eed70  scxt 0xff10,#0x8800
0eed74  scxt 0xfe10,#0xfc32
0eed78  nop
0eed7a  mov r0,0xf052
0eed7e  sub r0,0xf78e
0eed82  cmp r0,#0xbb8
0eed86  jmpr cc_ULE,0x0eed96
0eed88  bset 0xfd94.0x7
0eed8a  bset 0xfd94.0x8
0eed8c  bset 0xfd94.0x9
0eed8e  extr #0x1
0eed90  bclr 0xff78.0x7
0eed92  bfldl 0xff28,#0x2,#0x7
0eed96  LAB_0eed96: pop 0xfe10
0eed98  pop 0xff10
0eed9a  reti
*/
