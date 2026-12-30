// crk_isr_cc15_tooth @ 0eb318  (82 bytes)

/* vec 0x1F CC15IC (bank 0xFB88): crank tooth capture guard; in-gap unexpected tooth flags
   0xFDD4.0/12, out-of-gap reload T4=0xF996 & stall if period>0x5161 (30 rpm) */

void crk_isr_cc15_tooth(void)

{
  short sVar1;
  undefined2 uVar2;
  ushort uVar3;
  short sVar4;
  
  uVar3 = v_crk_sync_flags;
  if ((uVar3 & 4) == 0) {
    uVar2 = DAT_00f996;
    T4 = uVar2;
    sVar4 = CC15;
    sVar1 = v_crk_prev_stamp;
    if (0x5161 < (ushort)(sVar4 - sVar1)) {
      uVar3 = S0EIC;
      S0EIC = uVar3 & 0xffbf;
      uVar3 = T6IC;
      T6IC = uVar3 & 0xffbf;
      uVar3 = S0TIC;
      S0TIC = uVar3 & 0xffbf;
      uVar3 = CC6IC;
      CC6IC = uVar3 & 0xffbf;
      uVar3 = CC15IC;
      CC15IC = uVar3 & 0xffbf;
      uVar3 = T5IC;
      T5IC = uVar3 & 0xffbf;
      uVar3 = T4IC;
      T4IC = uVar3 & 0xffbf;
      uVar3 = T4CON;
      T4CON = uVar3 & 0xffbf;
      uVar3 = T01CON;
      T01CON = uVar3 & 0xffbf;
      uVar3 = T78CON;
      T78CON = uVar3 & 0xffbf;
      uVar3 = v_crk_sync_flags;
      v_crk_sync_flags = uVar3 | 0x80;
      uVar3 = v_crk_sync_flags;
      v_crk_sync_flags = uVar3 | 0x40;
      sVar1 = DAT_00f99a;
      DAT_00f99a = sVar1 + 1;
    }
  }
  else {
    uVar2 = T1;
    DAT_00f994 = uVar2;
    uVar3 = v_crk_sync_flags;
    v_crk_sync_flags = uVar3 | 1;
    uVar3 = v_crk_sync_flags;
    v_crk_sync_flags = uVar3 | 0x1000;
  }
  return;
}


/* ---- disassembly ----
0eb318  scxt 0xfe10,#0xfb88
0eb31c  nop
0eb31e  push r2
0eb320  jnb 0xfdd4.0x2,0x0eb330
0eb324  mov 0xf994,0xfe52
0eb328  bset 0xfdd4.0x0
0eb32a  addb RH3,#0x1
0eb32c  bset 0xfdd4.0xc
0eb32e  jmpr cc_UC,0x0eb364
0eb330  LAB_0eb330: mov 0xfe44,0xf996
0eb334  mov r2,0xfe9e
0eb338  sub r2,0xd508
0eb33c  cmp r2,#0x5161
0eb340  jmpr cc_ULE,0x0eb364
0eb342  extr #0x1
0eb344  bclr 0xff70.0x6
0eb346  bclr 0xff68.0x6
0eb348  extr #0x1
0eb34a  bclr 0xff6c.0x6
0eb34c  extr #0x1
0eb34e  bclr 0xff84.0x6
0eb350  bclr 0xff96.0x6
0eb352  bclr 0xff66.0x6
0eb354  bclr 0xff64.0x6
0eb356  bclr 0xff44.0x6
0eb358  bclr 0xff50.0x6
0eb35a  bclr 0xff20.0x6
0eb35c  bset 0xfdd4.0x7
0eb35e  bset 0xfdd4.0x6
0eb360  sub 0xf99a,0xff1e
0eb364  LAB_0eb364: pop r2
0eb366  pop 0xfe10
0eb368  reti
*/
