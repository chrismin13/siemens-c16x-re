// crk_isr_caprel @ 09dc56  (222 bytes)

/* WARNING: Removing unreachable block (ram,0x09dc70) */
/* WARNING: Removing unreachable block (ram,0x09dc78) */
/* WARNING: Removing unreachable block (ram,0x09dc74) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CORRECTS the older row, which had the two cases swapped. Crank edge seen by the capture timer.
   Inside the gap (0xFD8E.11 set) there should be no edges: it counts them, ignores very short ones,
   and stops everything after more than 2 (reason in 0xF750). Outside the gap it checks the tooth
   time and takes the engine as stopped above 6250 ticks */

void crk_isr_caprel(void)

{
  byte bVar1;
  ushort uVar2;
  undefined2 in_r2;
  
  if ((v_crk_flags2 & 0x800) == 0) {
    uVar2 = *(short *)(DAT_00fcfe + -2) - *(short *)(DAT_00fcfe + -4);
    if (0x15 < uVar2) {
      v_tooth_period = uVar2;
    }
    uVar2 = v_crk_flags2;
    if (0x186a < v_tooth_period) {
      S0EIC = S0EIC | 0xff;
      T6IC = T6IC | 0xff;
      __atomic(1);
      CC13IC = CC13IC | 0xff;
      __atomic(1);
      CC15IC = CC15IC | 0xff;
      T5IC = T5IC | 0xff;
      CRIC = CRIC | 0xff;
      T6CON = T6CON & 0xffbf;
      T5CON = T5CON & 0xffbf;
      T01CON = T01CON & 0xffbf;
      T78CON = T78CON & 0xffbf;
      v_crk_flags = v_crk_flags & 0xffbf | 8;
      v_crk_flags3 = v_crk_flags3 & 0xfffe;
      v_seg_time_t1 = 0xffff;
      DAT_00f732 = 0xffff;
      v_seg_period_t5 = 0xffff;
      v_tooth_period_x120 = 0xffff;
      uVar2 = v_crk_flags2 & 0xffef;
    }
  }
  else {
    if ((v_crk_flags2 & 0x100) == 0) {
      do {
                    /* WARNING: Do nothing block with infinite loop */
      } while( true );
    }
    bVar1 = (char)((ushort)in_r2 >> 8) + 1;
    uVar2 = v_crk_flags2 | 0x200;
    if (2 < bVar1) {
      S0EIC = S0EIC | 0xff;
      T6IC = T6IC | 0xff;
      __atomic(1);
      CC13IC = CC13IC | 0xff;
      __atomic(1);
      CC15IC = CC15IC | 0xff;
      T5IC = T5IC | 0xff;
      CRIC = CRIC | 0xff;
      T6CON = T6CON & 0xffbf;
      T5CON = T5CON & 0xffbf;
      T01CON = T01CON & 0xffbf;
      T78CON = T78CON & 0xffbf;
      v_crk_flags = v_crk_flags & 0xffbf | 8;
      v_crk_flags3 = v_crk_flags3 & 0xfffe;
      v_seg_time_t1 = 0xffff;
      DAT_00f732 = 0xffff;
      v_seg_period_t5 = 0xffff;
      v_tooth_period_x120 = 0xffff;
      _v_crk_sync_err = CONCAT11(bVar1,(char)in_r2);
      uVar2 = v_crk_flags2 & 0xffef | 0x200;
    }
  }
  v_crk_flags2 = uVar2;
  return;
}


/* ---- disassembly ----
09dc56  scxt 0xfe10,#0xf2c4
09dc5a  jnb 0xfd8e.0xb,0x09dcce
09dc5e  jb 0xfd8e.0x8,0x09dc7e
09dc62  mov r0,0xfe46
09dc66  add r0,#0x10
09dc6a  LAB_09dc6a: cmp r0,0xfe46
09dc6e  jmpr cc_NN,0x09dc6a
09dc70  bfldl 0xff6a,#0x0,#0x80
09dc74  jnb 0xffc0.0xf,0x09dc7e
09dc78  sub 0xf72e,0xff1e
09dc7c  jmpr cc_UC,0x09dd30
09dc7e  LAB_09dc7e: mov r8,0xfe52
09dc82  bset 0xfd8e.0x9
09dc84  addb RH2,#0x1
09dc86  cmpb RH2,#0x2
09dc88  jmpr cc_ULE,0x09dd30
09dc8a  mov 0xf750,r2
09dc8e  extr #0x1
09dc90  bfldl 0xff70,#0x0,#0xff
09dc94  bfldl 0xff68,#0x0,#0xff
09dc98  atomic #0x1
09dc9a  bfldl 0xff92,#0x0,#0xff
09dc9e  atomic #0x1
09dca0  bfldl 0xff96,#0x0,#0xff
09dca4  bfldl 0xff66,#0x0,#0xff
09dca8  bfldl 0xff6a,#0x0,#0xff
09dcac  bclr 0xff48.0x6
09dcae  bclr 0xff46.0x6
09dcb0  bclr 0xff50.0x6
09dcb2  bclr 0xff20.0x6
09dcb4  bclr 0xfd8c.0x6
09dcb6  bset 0xfd8c.0x3
09dcb8  bclr 0xfd90.0x0
09dcba  mov 0xf730,0xff1e
09dcbe  mov 0xf732,0xff1e
09dcc2  bclr 0xfd8e.0x4
09dcc4  mov 0xf788,0xff1e
09dcc8  mov 0xf744,0xff1e
09dccc  jmpr cc_UC,0x09dd30
09dcce  LAB_09dcce: mov r0,0xfcfe
09dcd2  mov r1,[r0+#0xfffc]
09dcd6  mov r0,[r0+#0xfffe]
09dcda  sub r0,r1
09dcdc  cmp r0,#0x16
09dce0  jmpr cc_NC,0x09dce8
09dce2  mov r0,0xf77c
09dce6  jmpr cc_UC,0x09dcec
09dce8  LAB_09dce8: mov 0xf77c,r0
09dcec  LAB_09dcec: cmp r0,#0x186a
09dcf0  jmpr cc_ULE,0x09dd30
09dcf2  extr #0x1
09dcf4  bfldl 0xff70,#0x0,#0xff
09dcf8  bfldl 0xff68,#0x0,#0xff
09dcfc  atomic #0x1
09dcfe  bfldl 0xff92,#0x0,#0xff
09dd02  atomic #0x1
09dd04  bfldl 0xff96,#0x0,#0xff
09dd08  bfldl 0xff66,#0x0,#0xff
09dd0c  bfldl 0xff6a,#0x0,#0xff
09dd10  bclr 0xff48.0x6
09dd12  bclr 0xff46.0x6
09dd14  bclr 0xff50.0x6
09dd16  bclr 0xff20.0x6
09dd18  bclr 0xfd8c.0x6
09dd1a  bset 0xfd8c.0x3
09dd1c  bclr 0xfd90.0x0
09dd1e  mov 0xf730,0xff1e
09dd22  mov 0xf732,0xff1e
09dd26  bclr 0xfd8e.0x4
09dd28  mov 0xf788,0xff1e
09dd2c  mov 0xf744,0xff1e
09dd30  LAB_09dd30: pop 0xfe10
09dd32  reti
*/
