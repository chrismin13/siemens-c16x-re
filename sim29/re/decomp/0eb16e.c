// crk_isr_t6_gap @ 0eb16e  (304 bytes)

/* vec 0x26 T6IC (bank 0xFB88): GPT2 T6 (fcpu/64, 2.667 us) virtual-tooth generator in 36-1
   missing-tooth gap (teeth 36/72) and cam-only backup mode (0xFDA6.9) */

void crk_isr_t6_gap(void)

{
  char cVar1;
  ushort uVar2;
  short sVar3;
  undefined2 uVar4;
  ushort uVar5;
  short sVar6;
  short sVar7;
  undefined2 in_r3;
  ushort unaff_r6;
  
  uVar2 = v_cam_crk_flags;
  if ((uVar2 & 0x200) == 0) {
    sVar7 = 0;
    uVar2 = v_crk_sync_flags;
    if ((uVar2 & 4) == 0) {
      uVar2 = T78CON;
      T78CON = uVar2 & 0xffbf;
      uVar2 = T01CON;
      T01CON = uVar2 & 0xffbf;
      uVar5 = S0EIC;
      uVar2 = v_crk_sync_flags;
      v_crk_sync_flags = uVar2 & 0xfffe | (uVar5 & 0x80) >> 7;
    }
    uVar2 = v_crk_sync_flags;
    v_crk_sync_flags = uVar2 | 2;
    uVar2 = v_crk_sync_flags;
    if ((uVar2 & 1) == 0) {
      uVar4 = T1;
      CC15 = uVar4;
      uVar4 = CC15;
      v_crk_prev_stamp = uVar4;
      uVar5 = T0;
      uVar2 = T7;
      sVar6 = T0;
      sVar3 = T7;
      if (sVar6 == sVar3 || uVar5 < uVar2) {
        sVar3 = T0;
        T0 = sVar3 + 1;
      }
      else {
        DAT_00f56d = DAT_00f56d + '\x01';
      }
      sVar3 = T7;
      T7 = sVar3 + 1;
    }
    else {
      uVar2 = v_crk_sync_flags;
      v_crk_sync_flags = uVar2 & 0xfffe;
      if ((byte)((ushort)in_r3 >> 8) < 3) {
        uVar2 = v_crk_sync_flags;
        if ((uVar2 & 4) != 0) {
          uVar5 = T0;
          uVar2 = T7;
          if (uVar5 < uVar2) {
            sVar3 = T0;
            T0 = sVar3 + 1;
            cVar1 = DAT_00f56c + '\x01';
            uVar2 = DAT_00fda8;
            if ((uVar2 & 1) == 0) {
              uVar5 = PSW;
              uVar2 = DAT_00fda8;
              DAT_00fda8 = uVar2 & 0xfffe | (uVar5 & 2) >> 1;
              uVar2 = DAT_00fda8;
              DAT_00f56c = cVar1;
              if ((uVar2 & 1) != 0) {
                sVar7 = 0x4c;
              }
            }
            else {
              uVar2 = DAT_00fda8;
              DAT_00fda8 = uVar2 & 0xfffe;
              uVar5 = T0;
              uVar2 = T7;
              if (uVar5 < uVar2) {
                uVar2 = S0EIC;
                S0EIC = uVar2 & 0xffbf;
                uVar2 = T6IC;
                T6IC = uVar2 & 0xffbf;
                uVar2 = S0TIC;
                S0TIC = uVar2 & 0xffbf;
                uVar2 = CC6IC;
                CC6IC = uVar2 & 0xffbf;
                uVar2 = CC15IC;
                CC15IC = uVar2 & 0xffbf;
                uVar2 = T5IC;
                T5IC = uVar2 & 0xffbf;
                uVar2 = T4IC;
                T4IC = uVar2 & 0xffbf;
                uVar2 = T4CON;
                T4CON = uVar2 & 0xffbf;
                uVar2 = T01CON;
                T01CON = uVar2 & 0xffbf;
                uVar2 = T78CON;
                T78CON = uVar2 & 0xffbf;
                uVar2 = v_crk_sync_flags;
                v_crk_sync_flags = uVar2 | 0x80;
                uVar2 = v_crk_sync_flags;
                v_crk_sync_flags = uVar2 | 0x40;
                sVar3 = DAT_00f99a;
                DAT_00f99a = sVar3 + 1;
                DAT_00f56c = DAT_00f56c + '\x02';
              }
              else if (unaff_r6 < 0x98) {
                sVar7 = 0x4c;
                DAT_00f56c = cVar1;
              }
              else {
                sVar7 = unaff_r6 - 0x4c;
                DAT_00f56c = cVar1;
              }
            }
          }
        }
        uVar2 = v_crk_sync_flags;
        v_crk_sync_flags = uVar2 | 8;
      }
      else {
        DAT_00f962 = in_r3;
        uVar2 = S0EIC;
        S0EIC = uVar2 & 0xffbf;
        uVar2 = T6IC;
        T6IC = uVar2 & 0xffbf;
        uVar2 = S0TIC;
        S0TIC = uVar2 & 0xffbf;
        uVar2 = CC6IC;
        CC6IC = uVar2 & 0xffbf;
        uVar2 = CC15IC;
        CC15IC = uVar2 & 0xffbf;
        uVar2 = T5IC;
        T5IC = uVar2 & 0xffbf;
        uVar2 = T4IC;
        T4IC = uVar2 & 0xffbf;
        uVar2 = T4CON;
        T4CON = uVar2 & 0xffbf;
        uVar2 = T01CON;
        T01CON = uVar2 & 0xffbf;
        uVar2 = T78CON;
        T78CON = uVar2 & 0xffbf;
        uVar2 = v_crk_sync_flags;
        v_crk_sync_flags = uVar2 | 0x80;
        uVar2 = v_crk_sync_flags;
        v_crk_sync_flags = uVar2 | 0x40;
        sVar3 = DAT_00f99a;
        DAT_00f99a = sVar3 + 1;
      }
    }
    if (sVar7 == 0) {
      T6 = unaff_r6;
    }
    else {
      T6 = sVar7;
    }
    uVar2 = T6IC;
    T6IC = uVar2 & 0xff7f;
  }
  else {
    uVar2 = DAT_00fda8;
    if ((uVar2 & 4) == 0) {
      uVar4 = T1;
      CC15 = uVar4;
      sVar3 = CC15;
      sVar7 = CAPREL;
      v_crk_prev_stamp = sVar3 - sVar7;
    }
    else {
      sVar3 = CC15;
      sVar7 = CAPREL;
      CC15 = sVar3 + sVar7;
      sVar7 = v_crk_prev_stamp;
      sVar3 = CAPREL;
      v_crk_prev_stamp = sVar7 + sVar3;
    }
    DAT_00f56f = DAT_00f56f + -1;
    if (DAT_00f56f == '\0') {
      uVar2 = T6CON;
      T6CON = uVar2 & 0xffbf;
      uVar2 = DAT_00fda8;
      if ((uVar2 & 4) != 0) {
        uVar2 = DAT_00fda8;
        DAT_00fda8 = uVar2 & 0xfffb;
        uVar4 = DAT_00f9a2;
        CAPREL = uVar4;
        uVar4 = CAPREL;
        T6 = uVar4;
        DAT_00f56f = DAT_00f56e;
        uVar2 = T6CON;
        T6CON = uVar2 | 0x40;
      }
    }
  }
  return;
}


/* ---- disassembly ----
0eb16e  scxt 0xfe10,#0xfb88
0eb172  jnb 0xfda6.0x9,0x0eb17a
0eb176  jmpa cc_UC,0x0eb25c
0eb17a  LAB_0eb17a: mov r2,0xff1c
0eb17e  jb 0xfdd4.0x2,0x0eb18c
0eb182  bclr 0xff20.0x6
0eb184  bclr 0xff50.0x6
0eb186  extr #0x1
0eb188  bmov 0xfdd4.0x0,0xff70.0x7
0eb18c  LAB_0eb18c: bset 0xfdd4.0x1
0eb18e  jbc 0xfdd4.0x0,0x0eb1b0
0eb192  mov 0xfe9e,0xfe52
0eb196  mov 0xd508,0xfe9e
0eb19a  cmp 0xfe50,0xf050
0eb19e  jmpr cc_ULE,0x0eb1a6
0eb1a0  subb 0xf56d,0xff1e
0eb1a4  jmpr cc_UC,0x0eb1aa
0eb1a6  LAB_0eb1a6: sub 0xfe50,0xff1e
0eb1aa  LAB_0eb1aa: sub 0xf050,0xff1e
0eb1ae  jmpr cc_UC,0x0eb248
0eb1b0  LAB_0eb1b0: cmpb RH3,#0x2
0eb1b2  jmpr cc_ULE,0x0eb1dc
0eb1b4  mov 0xf962,r3
0eb1b8  extr #0x1
0eb1ba  bclr 0xff70.0x6
0eb1bc  bclr 0xff68.0x6
0eb1be  extr #0x1
0eb1c0  bclr 0xff6c.0x6
0eb1c2  extr #0x1
0eb1c4  bclr 0xff84.0x6
0eb1c6  bclr 0xff96.0x6
0eb1c8  bclr 0xff66.0x6
0eb1ca  bclr 0xff64.0x6
0eb1cc  bclr 0xff44.0x6
0eb1ce  bclr 0xff50.0x6
0eb1d0  bclr 0xff20.0x6
0eb1d2  bset 0xfdd4.0x7
0eb1d4  bset 0xfdd4.0x6
0eb1d6  sub 0xf99a,0xff1e
0eb1da  jmpr cc_UC,0x0eb248
0eb1dc  LAB_0eb1dc: jnb 0xfdd4.0x2,0x0eb244
0eb1e0  cmp 0xfe50,0xf050
0eb1e4  jmpr cc_NC,0x0eb244
0eb1e6  sub 0xfe50,0xff1e
0eb1ea  subb 0xf56c,0xff1e
0eb1ee  jbc 0xfda8.0x0,0x0eb204
0eb1f2  cmp 0xfe50,0xf050
0eb1f6  bmov 0xfda8.0x0,0xff10.0x1
0eb1fa  jnb 0xfda8.0x0,0x0eb244
0eb1fe  mov r2,#0x4c
0eb202  jmpr cc_UC,0x0eb244
0eb204  LAB_0eb204: cmp 0xfe50,0xf050
0eb208  jmpr cc_NC,0x0eb232
0eb20a  subb 0xf56c,0xff1e
0eb20e  extr #0x1
0eb210  bclr 0xff70.0x6
0eb212  bclr 0xff68.0x6
0eb214  extr #0x1
0eb216  bclr 0xff6c.0x6
0eb218  extr #0x1
0eb21a  bclr 0xff84.0x6
0eb21c  bclr 0xff96.0x6
0eb21e  bclr 0xff66.0x6
0eb220  bclr 0xff64.0x6
0eb222  bclr 0xff44.0x6
0eb224  bclr 0xff50.0x6
0eb226  bclr 0xff20.0x6
0eb228  bset 0xfdd4.0x7
0eb22a  bset 0xfdd4.0x6
0eb22c  sub 0xf99a,0xff1e
0eb230  jmpr cc_UC,0x0eb244
0eb232  LAB_0eb232: cmp r6,#0x98
0eb236  jmpr cc_NC,0x0eb23e
0eb238  mov r2,#0x4c
0eb23c  jmpr cc_UC,0x0eb244
0eb23e  LAB_0eb23e: mov r2,r6
0eb240  sub r2,#0x4c
0eb244  LAB_0eb244: bset 0xfdd4.0x3
0eb246  jmpr cc_UC,0x0eb248
0eb248  LAB_0eb248: cmp r2,0xff1c
0eb24c  jmpr cc_EQ,0x0eb254
0eb24e  mov 0xfe48,r2
0eb252  jmpr cc_UC,0x0eb258
0eb254  LAB_0eb254: mov 0xfe48,r6
0eb258  LAB_0eb258: bclr 0xff68.0x7
0eb25a  jmpr cc_UC,0x0eb29a
0eb25c  LAB_0eb25c: jb 0xfda8.0x2,0x0eb272
0eb260  mov 0xfe9e,0xfe52
0eb264  mov r2,0xfe9e
0eb268  sub r2,0xfe4a
0eb26c  mov 0xd508,r2
0eb270  jmpr cc_UC,0x0eb27a
0eb272  LAB_0eb272: add 0xfe9e,0xfe4a
0eb276  add 0xd508,0xfe4a
0eb27a  LAB_0eb27a: addb 0xf56f,0xff1e
0eb27e  jmpr cc_NE,0x0eb29a
0eb280  bclr 0xff48.0x6
0eb282  jnb 0xfda8.0x2,0x0eb29a
0eb286  bclr 0xfda8.0x2
0eb288  mov 0xfe4a,0xf9a2
0eb28c  mov 0xfe48,0xfe4a
0eb290  movb RL2,0xf56e
0eb294  movb 0xf56f,RL2
0eb298  bset 0xff48.0x6
0eb29a  LAB_0eb29a: pop 0xfe10
0eb29c  reti
*/
