// io_odrvB_frame @ 09525a  (1864 bytes)

/* Reads the last answer of driver chip B and sends the next frame: instruction for instruction the
   same as 09466c, with outputs FDD0, test pulses FDD4, answer from CDAB and frame built at CDB9.
   Starts the transfer with FDEA.12 and a software CC20 interrupt (0a1722) */

void io_odrvB_frame(void)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  ushort uVar4;
  ushort uVar5;
  
  if (((v_spi_req & 0x10) != 0) || ((v_spi_req & 0x1000) != 0)) {
    DAT_00cdfd = 1;
    PSW = PSW & 0xffbf | ((v_spi_req & 0x1000) >> 0xc) << 6;
    v_spi_req = v_spi_req & 0xffef;
    goto LAB_095462;
  }
  if (DAT_00ce03 == '\x01') goto LAB_095462;
  if (DAT_00ce03 == '\x02') {
    DAT_00f962 = CONCAT11(DAT_00cdac,DAT_00cdad);
    goto LAB_095462;
  }
  if (DAT_00cdfe == '\a') {
    io_odrvB_diag_decode(DAT_00cdad,DAT_00cdae,DAT_00cdaf,DAT_00cdb0,DAT_00cdac);
    io_odrvB_diag_decode(DAT_00cdb1,DAT_00cdae,DAT_00cdaf,DAT_00cdb0,DAT_00cdac);
  }
  else if (DAT_00cdfe == '\b') {
    io_odrvB_diag_decode(DAT_00cdae,DAT_00cdad,DAT_00cdaf,DAT_00cdb0,DAT_00cdac);
    io_odrvB_diag_decode(DAT_00cdae,DAT_00cdb1,DAT_00cdaf,DAT_00cdb0,DAT_00cdac);
  }
  else if (DAT_00cdfe == '\t') {
    io_odrvB_diag_decode(DAT_00cdae,DAT_00cdaf,DAT_00cdad,DAT_00cdb0,DAT_00cdac);
    io_odrvB_diag_decode(DAT_00cdae,DAT_00cdaf,DAT_00cdb1,DAT_00cdb0,DAT_00cdac);
  }
  else if (DAT_00cdfe == '\n') {
    io_odrvB_diag_decode(DAT_00cdae,DAT_00cdaf,DAT_00cdb0,DAT_00cdad,DAT_00cdac);
    io_odrvB_diag_decode(DAT_00cdae,DAT_00cdaf,DAT_00cdb0,DAT_00cdb1,DAT_00cdac);
  }
  else {
    io_odrvB_diag_decode(DAT_00cdad,DAT_00cdae,DAT_00cdaf,DAT_00cdb0,DAT_00cdac);
  }
  if (DAT_00ce03 == '\x03') {
    if (DAT_00cdfe == '\x06') {
      uVar4 = io_odrvB_cfg_check1(DAT_00cdb2,DAT_00cdb4,DAT_00cdb5);
      DAT_00f964 = DAT_00f964 | uVar4;
      DAT_00ce00 = (undefined1)((short)~(ushort)DAT_00cdb6 >> 4);
    }
    else {
      uVar4 = io_odrvB_cfg_check1(DAT_00cdb3,DAT_00cdb5,DAT_00cdb6);
      DAT_00f964 = DAT_00f964 | uVar4;
      DAT_00ce00 = (undefined1)((short)~(ushort)DAT_00cdb7 >> 4);
    }
    goto LAB_095462;
  }
  if (DAT_00ce03 == '\x04') {
    if (DAT_00cdfe == '\x06') {
      uVar4 = io_odrvB_cfg_check2(DAT_00cdb2,DAT_00cdb3);
      DAT_00f966 = DAT_00f966 | uVar4;
LAB_095438:
      DAT_00ce00 = (undefined1)((short)~(ushort)DAT_00cdb1 >> 4);
      goto LAB_095462;
    }
    uVar4 = io_odrvB_cfg_check2(DAT_00cdb3,DAT_00cdb4);
    DAT_00f966 = DAT_00f966 | uVar4;
  }
  else if (DAT_00cdfe == '\x06') goto LAB_095438;
  DAT_00ce00 = (undefined1)((short)~(ushort)DAT_00cdb2 >> 4);
LAB_095462:
  DAT_00f978 = DAT_00f976;
  DAT_00f976 = v_odrvB_out;
  DAT_00ce01 = 0;
  if (DAT_00cdfc == '\0') {
    bVar3 = (byte)(v_odrvB_out >> 8);
    if ((v_sys_flags & 4) == 0) {
      DAT_00ce03 = '\x05';
      if (v_odrvB_toggle == 0) {
        DAT_00cdfe = '\x06';
        DAT_00cdba = (byte)v_odrvB_out & 0xf | 0x20;
        DAT_00cdbb = (byte)v_odrvB_out >> 4 | 0x30;
        DAT_00cdbc = bVar3 & 0xf | 0x40;
        DAT_00cdbd = bVar3 >> 4 | 0x50;
        bVar3 = 5;
      }
      else {
        bVar3 = io_prior4_b(v_odrvB_toggle);
        uVar4 = 0x8000 >> (ushort)bVar3;
        if ((v_odrvB_out & uVar4) == 0) {
          uVar5 = v_odrvB_out | uVar4;
        }
        else {
          uVar5 = v_odrvB_out & ~uVar4;
        }
        bVar1 = (byte)(v_odrvB_out >> 8);
        if ((bVar3 < 0x10) && (0xb < bVar3)) {
          DAT_00cdfe = '\a';
          DAT_00cdba = (byte)uVar5 & 0xf | 0x20;
          DAT_00cdbb = (byte)v_odrvB_out >> 4 | 0x30;
          DAT_00cdbc = bVar1 & 0xf | 0x40;
          DAT_00cdbd = bVar1 >> 4 | 0x50;
          DAT_00cdbe = (byte)v_odrvB_out & 0xf | 0x20;
        }
        else if ((bVar3 < 0xc) && (7 < bVar3)) {
          DAT_00cdfe = '\b';
          DAT_00cdba = (byte)((uVar5 & 0xff) >> 4) | 0x30;
          DAT_00cdbb = (byte)v_odrvB_out & 0xf | 0x20;
          DAT_00cdbc = bVar1 & 0xf | 0x40;
          DAT_00cdbd = bVar1 >> 4 | 0x50;
          DAT_00cdbe = (byte)v_odrvB_out >> 4 | 0x30;
        }
        else {
          bVar2 = (byte)(uVar5 >> 8);
          if ((bVar3 < 8) && (3 < bVar3)) {
            DAT_00cdfe = '\t';
            DAT_00cdba = bVar2 & 0xf | 0x40;
            DAT_00cdbb = (byte)v_odrvB_out & 0xf | 0x20;
            DAT_00cdbc = (byte)v_odrvB_out >> 4 | 0x30;
            DAT_00cdbd = bVar1 >> 4 | 0x50;
            DAT_00cdbe = bVar1 & 0xf | 0x40;
          }
          else {
            DAT_00cdfe = '\n';
            DAT_00cdba = bVar2 >> 4 | 0x50;
            DAT_00cdbb = (byte)v_odrvB_out & 0xf | 0x20;
            DAT_00cdbc = (byte)v_odrvB_out >> 4 | 0x30;
            DAT_00cdbd = bVar1 & 0xf | 0x40;
            DAT_00cdbe = bVar1 >> 4 | 0x50;
          }
        }
        bVar3 = 6;
        v_odrvB_toggle = v_odrvB_toggle & ~uVar4;
      }
      DAT_00cdb9 = 0x90;
      if (DAT_00cdff == '\x10') {
        DAT_00ce03 = '\x02';
        DAT_00cdff = '@';
        DAT_00cdb9 = 1;
        bVar3 = 2;
        DAT_00cdba = 2;
      }
      else if (DAT_00cdff == ' ') {
        DAT_00ce03 = '\x03';
        DAT_00cdff = '@';
        (&DAT_00cdb9)[bVar3] = DAT_00ce05 | 0xd0;
        (&DAT_00cdb9)[(byte)(bVar3 + 1)] = DAT_00ce04 | 0xb0;
        (&DAT_00cdb9)[(byte)(bVar3 + 2)] = DAT_00ce07 | 0xe0;
        bVar1 = bVar3 + 4;
        (&DAT_00cdb9)[(byte)(bVar3 + 3)] = DAT_00ce06 | 0xc0;
        bVar3 = bVar3 + 5;
        (&DAT_00cdb9)[bVar1] = DAT_00ce08 | 0xf0;
      }
      else if (DAT_00cdff == '0') {
        DAT_00ce03 = '\x04';
        DAT_00cdff = '@';
        (&DAT_00cdb9)[bVar3] = DAT_00ce0a | 0xa0;
        bVar1 = bVar3 + 2;
        (&DAT_00cdb9)[(byte)(bVar3 + 1)] = DAT_00ce09 | 0x10;
        bVar3 = bVar3 + 3;
        (&DAT_00cdb9)[bVar1] = DAT_00ce0b | 0x70;
      }
      if ((DAT_00cdff != '0') && (DAT_00cdff != '\x10')) {
        (&DAT_00cdb9)[bVar3] = DAT_00ce0a | 0xa0;
        bVar3 = bVar3 + 1;
      }
      DAT_00ce02 = bVar3 + 1;
      (&DAT_00cdb9)[bVar3] = 1;
    }
    else {
      DAT_00cdff = '@';
      DAT_00ce02 = '\x0e';
      DAT_00cdb9 = 1;
      DAT_00cdba = 2;
      DAT_00cdbb = DAT_00ce05 | 0xd0;
      DAT_00cdbc = DAT_00ce04 | 0xb0;
      DAT_00cdbd = DAT_00ce07 | 0xe0;
      DAT_00cdbe = DAT_00ce06 | 0xc0;
      DAT_00cdbf = DAT_00ce08 | 0xf0;
      DAT_00cdc0 = DAT_00ce0a | 0xa0;
      DAT_00cdc1 = DAT_00ce09 | 0x10;
      DAT_00cdc2 = DAT_00ce0b | 0x70;
      DAT_00cdc3 = (byte)v_odrvB_out & 0xf | 0x20;
      DAT_00cdc4 = (byte)v_odrvB_out >> 4 | 0x30;
      DAT_00cdc5 = bVar3 & 0xf | 0x40;
      DAT_00cdc6 = bVar3 >> 4 | 0x50;
      DAT_00ce01 = 1;
    }
    DAT_00fdf2 = 0xffff;
    v_spi_req = v_spi_req | 0x1000;
    T6IC = T6IC & 0xff7f | 0x80;
  }
  else {
    DAT_00ce03 = '\x01';
  }
  return;
}


/* ---- disassembly ----
09525a  mov [-r0],r6
09525c  jb 0xfdea.0x4,0x095264
095260  jnb 0xfdea.0xc,0x095274
095264  LAB_095264: movb RL6,#0x1
095266  movb 0xcdfd,RL6
09526a  bmov 0xff10.0x6,0xfdea.0xc
09526e  bclr 0xfdea.0x4
095270  jmpa cc_UC,0x095462
095274  LAB_095274: movb RL6,0xce03
095278  cmpb RL6,#0x1
09527a  jmpa cc_EQ,0x095462
09527e  movb RL6,0xce03
095282  cmpb RL6,#0x2
095284  jmpr cc_NE,0x09529a
095286  movbz r6,0xcdac
09528a  shl r6,#0x8
09528c  movbz r12,0xcdad
095290  or r6,r12
095292  mov 0xf962,r6
095296  jmpa cc_UC,0x095462
09529a  LAB_09529a: movb RL6,0xcdfe
09529e  cmpb RL6,#0x7
0952a0  jmpr cc_EQ,0x0952bc
0952a2  cmpb RL6,#0x8
0952a6  jmpr cc_EQ,0x0952f6
0952a8  cmpb RL6,#0x9
0952ac  jmpa cc_EQ,0x095330
0952b0  cmpb RL6,#0xa
0952b4  jmpa cc_EQ,0x095368
0952b8  jmpa cc_UC,0x0953a0
0952bc  LAB_0952bc: movbz r6,0xcdac
0952c0  mov [-r0],r6
0952c2  movbz r12,0xcdad
0952c6  movbz r13,0xcdae
0952ca  movbz r14,0xcdaf
0952ce  movbz r15,0xcdb0
0952d2  calls 0x0959a2
0952d6  movbz r6,0xcdac
0952da  mov [r0],r6
0952dc  movbz r12,0xcdb1
0952e0  movbz r13,0xcdae
0952e4  movbz r14,0xcdaf
0952e8  movbz r15,0xcdb0
0952ec  calls 0x0959a2
0952f0  add r0,#0x2
0952f2  jmpa cc_UC,0x0953bc
0952f6  LAB_0952f6: movbz r6,0xcdac
0952fa  mov [-r0],r6
0952fc  movbz r12,0xcdae
095300  movbz r13,0xcdad
095304  movbz r14,0xcdaf
095308  movbz r15,0xcdb0
09530c  calls 0x0959a2
095310  movbz r6,0xcdac
095314  mov [r0],r6
095316  movbz r12,0xcdae
09531a  movbz r13,0xcdb1
09531e  movbz r14,0xcdaf
095322  movbz r15,0xcdb0
095326  calls 0x0959a2
09532a  add r0,#0x2
09532c  jmpa cc_UC,0x0953bc
095330  LAB_095330: movbz r6,0xcdac
095334  mov [-r0],r6
095336  movbz r12,0xcdae
09533a  movbz r13,0xcdaf
09533e  movbz r14,0xcdad
095342  movbz r15,0xcdb0
095346  calls 0x0959a2
09534a  movbz r6,0xcdac
09534e  mov [r0],r6
095350  movbz r12,0xcdae
095354  movbz r13,0xcdaf
095358  movbz r14,0xcdb1
09535c  movbz r15,0xcdb0
095360  calls 0x0959a2
095364  add r0,#0x2
095366  jmpr cc_UC,0x0953bc
095368  LAB_095368: movbz r6,0xcdac
09536c  mov [-r0],r6
09536e  movbz r12,0xcdae
095372  movbz r13,0xcdaf
095376  movbz r14,0xcdb0
09537a  movbz r15,0xcdad
09537e  calls 0x0959a2
095382  movbz r6,0xcdac
095386  mov [r0],r6
095388  movbz r12,0xcdae
09538c  movbz r13,0xcdaf
095390  movbz r14,0xcdb0
095394  movbz r15,0xcdb1
095398  calls 0x0959a2
09539c  add r0,#0x2
09539e  jmpr cc_UC,0x0953bc
0953a0  LAB_0953a0: movbz r6,0xcdac
0953a4  mov [-r0],r6
0953a6  movbz r12,0xcdad
0953aa  movbz r13,0xcdae
0953ae  movbz r14,0xcdaf
0953b2  movbz r15,0xcdb0
0953b6  calls 0x0959a2
0953ba  add r0,#0x2
0953bc  LAB_0953bc: movb RL6,0xce03
0953c0  cmpb RL6,#0x3
0953c2  jmpr cc_EQ,0x0953ca
0953c4  cmpb RL6,#0x4
0953c6  jmpr cc_EQ,0x095416
0953c8  jmpr cc_UC,0x095430
0953ca  LAB_0953ca: movb RL6,0xcdfe
0953ce  cmpb RL6,#0x6
0953d0  jmpr cc_NE,0x0953f4
0953d2  movbz r12,0xcdb2
0953d6  movbz r13,0xcdb4
0953da  movbz r14,0xcdb5
0953de  calls 0x095a84
0953e2  or 0xf964,r4
0953e6  movbz r6,0xcdb6
0953ea  cpl r6
0953ec  ashr r6,#0x4
0953ee  movb 0xce00,RL6
0953f2  jmpr cc_UC,0x095462
0953f4  LAB_0953f4: movbz r12,0xcdb3
0953f8  movbz r13,0xcdb5
0953fc  movbz r14,0xcdb6
095400  calls 0x095a84
095404  or 0xf964,r4
095408  movbz r6,0xcdb7
09540c  cpl r6
09540e  ashr r6,#0x4
095410  movb 0xce00,RL6
095414  jmpr cc_UC,0x095462
095416  LAB_095416: movb RL6,0xcdfe
09541a  cmpb RL6,#0x6
09541c  jmpr cc_NE,0x095446
09541e  movbz r12,0xcdb2
095422  movbz r13,0xcdb3
095426  calls 0x095b18
09542a  or 0xf966,r4
09542e  jmpr cc_UC,0x095438
095430  LAB_095430: movb RL6,0xcdfe
095434  cmpb RL6,#0x6
095436  jmpr cc_NE,0x095456
095438  LAB_095438: movbz r6,0xcdb1
09543c  cpl r6
09543e  ashr r6,#0x4
095440  movb 0xce00,RL6
095444  jmpr cc_UC,0x095462
095446  LAB_095446: movbz r12,0xcdb3
09544a  movbz r13,0xcdb4
09544e  calls 0x095b18
095452  or 0xf966,r4
095456  LAB_095456: movbz r6,0xcdb2
09545a  cpl r6
09545c  ashr r6,#0x4
09545e  movb 0xce00,RL6
095462  LAB_095462: mov r6,0xf976
095466  mov 0xf978,r6
09546a  mov r6,0xfdd0
09546e  mov 0xf976,r6
095472  movb 0xce01,0xff1c
095476  movb RL6,0xcdfc
09547a  cmpb RL6,#0x0
09547c  jmpr cc_EQ,0x095488
09547e  movb RL6,#0x1
095480  movb 0xce03,RL6
095484  jmpa cc_UC,0x09599e
095488  LAB_095488: jnb 0xfd96.0x2,0x095554
09548c  movb RL6,#0x40
095490  movb 0xcdff,RL6
095494  movb RL1,#0xe
095496  movb 0xce02,RL1
09549a  movb RL2,#0x1
09549c  movb 0xcdb9,RL2
0954a0  movb RL3,#0x2
0954a2  movb 0xcdba,RL3
0954a6  movb RL4,0xce05
0954aa  orb RL4,#0xd0
0954ae  movb 0xcdbb,RL4
0954b2  movb RL4,0xce04
0954b6  orb RL4,#0xb0
0954ba  movb 0xcdbc,RL4
0954be  movb RL4,0xce07
0954c2  orb RL4,#0xe0
0954c6  movb 0xcdbd,RL4
0954ca  movb RL4,0xce06
0954ce  orb RL4,#0xc0
0954d2  movb 0xcdbe,RL4
0954d6  movb RL4,0xce08
0954da  orb RL4,#0xf0
0954de  movb 0xcdbf,RL4
0954e2  movb RL4,0xce0a
0954e6  orb RL4,#0xa0
0954ea  movb 0xcdc0,RL4
0954ee  movb RL4,0xce09
0954f2  bset r4.0x4
0954f4  movb 0xcdc1,RL4
0954f8  movb RL4,0xce0b
0954fc  orb RL4,#0x70
095500  movb 0xcdc2,RL4
095504  movb RL4,0xfdd0
095508  andb RL4,#0xf
09550c  bset r4.0x5
09550e  movb 0xcdc3,RL4
095512  movb RL4,0xfdd0
095516  movbz r4,RL4
095518  shr r4,#0x4
09551a  andb RL4,#0xf
09551e  orb RL4,#0x30
095522  movb 0xcdc4,RL4
095526  mov r12,0xfdd0
09552a  shr r12,#0x8
09552c  and r12,#0xf
095530  bset r12.0x6
095532  mov r4,r12
095534  movb 0xcdc5,RL4
095538  mov r12,0xfdd0
09553c  shr r12,#0xc
09553e  and r12,#0xf
095542  or r12,#0x50
095546  mov r4,r12
095548  movb 0xcdc6,RL4
09554c  movb 0xce01,RL2
095550  jmpa cc_UC,0x095992
095554  LAB_095554: movb RL6,#0x5
095556  movb 0xce03,RL6
09555a  mov r12,0xfdd4
09555e  cmp r12,#0x0
095560  jmpa cc_EQ,0x0957f4
095564  mov r12,0xfdd4
095568  calls 0x095bd6
09556c  movb RL6,RL4
09556e  movbz r12,RL6
095570  mov r13,#0x8000
095574  shr r13,r12
095576  mov r12,0xfdd0
09557a  mov r14,r12
09557c  and r14,r13
09557e  jmpr cc_EQ,0x095588
095580  mov r14,r13
095582  cpl r14
095584  and r12,r14
095586  jmpr cc_UC,0x09558a
095588  LAB_095588: or r12,r13
09558a  LAB_09558a: cmpb RL6,#0xf
09558e  jmpa cc_UGT,0x095626
095592  cmpb RL6,#0xb
095596  jmpa cc_ULE,0x095626
09559a  movb RL6,#0x7
09559c  movb 0xcdfe,RL6
0955a0  movb RL1,#0x1
0955a2  movb RL2,#0x90
0955a6  movb 0xcdb9,RL2
0955aa  mov r3,r12
0955ac  andb RL3,#0xf
0955b0  bset r3.0x5
0955b2  mov r4,r1
0955b4  movb RL1,#0x2
0955b6  mov r12,r1
0955b8  mov r1,r4
0955ba  movbz r14,RL1
0955bc  movb [r14+#0xcdb9],RL3
0955c0  mov r1,r12
0955c2  movb RL3,0xfdd0
0955c6  movbz r3,RL3
0955c8  shr r3,#0x4
0955ca  andb RL3,#0xf
0955ce  orb RL3,#0x30
0955d2  movb RL4,RL1
0955d4  addb RL1,#0x1
0955d6  movbz r12,RL4
0955d8  movb [r12+#0xcdb9],RL3
0955dc  mov r12,0xfdd0
0955e0  shr r12,#0x8
0955e2  and r12,#0xf
0955e6  bset r12.0x6
0955e8  mov r3,r12
0955ea  movb RL4,RL1
0955ec  addb RL1,#0x1
0955ee  movbz r12,RL4
0955f0  movb [r12+#0xcdb9],RL3
0955f4  mov r12,0xfdd0
0955f8  shr r12,#0xc
0955fa  and r12,#0xf
0955fe  or r12,#0x50
095602  mov r3,r12
095604  movb RL4,RL1
095606  addb RL1,#0x1
095608  movbz r12,RL4
09560a  movb [r12+#0xcdb9],RL3
09560e  movb RL3,0xfdd0
095612  andb RL3,#0xf
095616  bset r3.0x5
095618  movb RL4,RL1
09561a  caseD_81: addb RL1,#0x1
09561c  movbz r12,RL4
09561e  movb [r12+#0xcdb9],RL3
095622  jmpa cc_UC,0x0957ec
095626  LAB_095626: cmpb RL6,#0xb
09562a  jmpa cc_UGT,0x0956c6
09562e  cmpb RL6,#0x7
095630  jmpa cc_ULE,0x0956c6
095634  movb RL6,#0x8
095636  movb 0xcdfe,RL6
09563a  movb RL1,#0x1
09563c  movb RL2,#0x90
095640  movb 0xcdb9,RL2
095644  mov r3,r12
095646  movbz r3,RL3
095648  shr r3,#0x4
09564a  andb RL3,#0xf
09564e  orb RL3,#0x30
095652  mov r4,r1
095654  movb RL1,#0x2
095656  mov r12,r1
095658  mov r1,r4
09565a  movbz r14,RL1
09565c  movb [r14+#0xcdb9],RL3
095660  mov r1,r12
095662  movb RL3,0xfdd0
095666  andb RL3,#0xf
09566a  bset r3.0x5
09566c  movb RL4,RL1
09566e  addb RL1,#0x1
095670  movbz r12,RL4
095672  movb [r12+#0xcdb9],RL3
095676  mov r12,0xfdd0
09567a  shr r12,#0x8
09567c  and r12,#0xf
095680  bset r12.0x6
095682  mov r3,r12
095684  movb RL4,RL1
095686  addb RL1,#0x1
095688  movbz r12,RL4
09568a  movb [r12+#0xcdb9],RL3
09568e  mov r12,0xfdd0
095692  shr r12,#0xc
095694  and r12,#0xf
095698  or r12,#0x50
09569c  mov r3,r12
09569e  movb RL4,RL1
0956a0  addb RL1,#0x1
0956a2  movbz r12,RL4
0956a4  movb [r12+#0xcdb9],RL3
0956a8  movb RL3,0xfdd0
0956ac  movbz r3,RL3
0956ae  shr r3,#0x4
0956b0  andb RL3,#0xf
0956b4  orb RL3,#0x30
0956b8  movb RL4,RL1
0956ba  addb RL1,#0x1
0956bc  movbz r12,RL4
0956be  movb [r12+#0xcdb9],RL3
0956c2  jmpa cc_UC,0x0957ec
0956c6  LAB_0956c6: cmpb RL6,#0x7
0956c8  jmpa cc_UGT,0x095760
0956cc  cmpb RL6,#0x3
0956ce  jmpa cc_ULE,0x095760
0956d2  movb RL6,#0x9
0956d4  movb 0xcdfe,RL6
0956d8  movb RL1,#0x1
0956da  movb RL2,#0x90
0956de  movb 0xcdb9,RL2
0956e2  shr r12,#0x8
0956e4  and r12,#0xf
0956e8  bset r12.0x6
0956ea  mov r3,r12
0956ec  mov r4,r1
0956ee  movb RL1,#0x2
0956f0  mov r12,r1
0956f2  mov r1,r4
0956f4  movbz r14,RL1
0956f6  movb [r14+#0xcdb9],RL3
0956fa  mov r1,r12
0956fc  movb RL3,0xfdd0
095700  andb RL3,#0xf
095704  bset r3.0x5
095706  movb RL4,RL1
095708  addb RL1,#0x1
09570a  movbz r12,RL4
09570c  movb [r12+#0xcdb9],RL3
095710  movb RL3,0xfdd0
095714  movbz r3,RL3
095716  shr r3,#0x4
095718  andb RL3,#0xf
09571c  orb RL3,#0x30
095720  movb RL4,RL1
095722  addb RL1,#0x1
095724  movbz r12,RL4
095726  movb [r12+#0xcdb9],RL3
09572a  mov r12,0xfdd0
09572e  shr r12,#0xc
095730  and r12,#0xf
095734  or r12,#0x50
095738  mov r3,r12
09573a  movb RL4,RL1
09573c  addb RL1,#0x1
09573e  movbz r12,RL4
095740  movb [r12+#0xcdb9],RL3
095744  mov r12,0xfdd0
095748  shr r12,#0x8
09574a  and r12,#0xf
09574e  bset r12.0x6
095750  mov r3,r12
095752  movb RL4,RL1
095754  addb RL1,#0x1
095756  movbz r12,RL4
095758  movb [r12+#0xcdb9],RL3
09575c  jmpa cc_UC,0x0957ec
095760  LAB_095760: movb RL6,#0xa
095762  movb 0xcdfe,RL6
095766  movb RL1,#0x1
095768  movb RL2,#0x90
09576c  movb 0xcdb9,RL2
095770  shr r12,#0xc
095772  and r12,#0xf
095776  or r12,#0x50
09577a  mov r3,r12
09577c  mov r4,r1
09577e  movb RL1,#0x2
095780  mov r12,r1
095782  mov r1,r4
095784  movbz r14,RL1
095786  movb [r14+#0xcdb9],RL3
09578a  mov r1,r12
09578c  movb RL3,0xfdd0
095790  andb RL3,#0xf
095794  bset r3.0x5
095796  movb RL4,RL1
095798  addb RL1,#0x1
09579a  movbz r12,RL4
09579c  movb [r12+#0xcdb9],RL3
0957a0  movb RL3,0xfdd0
0957a4  movbz r3,RL3
0957a6  shr r3,#0x4
0957a8  andb RL3,#0xf
0957ac  orb RL3,#0x30
0957b0  movb RL4,RL1
0957b2  addb RL1,#0x1
0957b4  movbz r12,RL4
0957b6  movb [r12+#0xcdb9],RL3
0957ba  mov r12,0xfdd0
0957be  shr r12,#0x8
0957c0  and r12,#0xf
0957c4  bset r12.0x6
0957c6  mov r3,r12
0957c8  movb RL4,RL1
0957ca  addb RL1,#0x1
0957cc  movbz r12,RL4
0957ce  movb [r12+#0xcdb9],RL3
0957d2  mov r12,0xfdd0
0957d6  shr r12,#0xc
0957d8  and r12,#0xf
0957dc  or r12,#0x50
0957e0  mov r3,r12
0957e2  movb RL4,RL1
0957e4  addb RL1,#0x1
0957e6  movbz r12,RL4
0957e8  movb [r12+#0xcdb9],RL3
0957ec  LAB_0957ec: cpl r13
0957ee  and 0xfdd4,r13
0957f2  jmpr cc_UC,0x09586a
0957f4  LAB_0957f4: movb RL6,#0x6
0957f6  movb 0xcdfe,RL6
0957fa  movb RL1,#0x1
0957fc  movb RL2,#0x90
095800  movb 0xcdb9,RL2
095804  movb RL3,0xfdd0
095808  andb RL3,#0xf
09580c  bset r3.0x5
09580e  mov r4,r1
095810  movb RL1,#0x2
095812  mov r12,r1
095814  mov r1,r4
095816  movbz r13,RL1
095818  movb [r13+#0xcdb9],RL3
09581c  mov r1,r12
09581e  movb RL3,0xfdd0
095822  movbz r3,RL3
095824  shr r3,#0x4
095826  andb RL3,#0xf
09582a  orb RL3,#0x30
09582e  movb RL4,RL1
095830  addb RL1,#0x1
095832  movbz r12,RL4
095834  movb [r12+#0xcdb9],RL3
095838  mov r12,0xfdd0
09583c  shr r12,#0x8
09583e  and r12,#0xf
095842  bset r12.0x6
095844  mov r3,r12
095846  movb RL4,RL1
095848  addb RL1,#0x1
09584a  movbz r12,RL4
09584c  movb [r12+#0xcdb9],RL3
095850  mov r12,0xfdd0
095854  shr r12,#0xc
095856  and r12,#0xf
09585a  or r12,#0x50
09585e  mov r3,r12
095860  movb RL4,RL1
095862  addb RL1,#0x1
095864  movbz r12,RL4
095866  movb [r12+#0xcdb9],RL3
09586a  LAB_09586a: movb RL6,0xcdff
09586e  cmpb RL6,#0x10
095872  jmpr cc_EQ,0x095886
095874  cmpb RL6,#0x20
095878  jmpr cc_EQ,0x0958b0
09587a  cmpb RL6,#0x30
09587e  jmpa cc_EQ,0x09591a
095882  jmpa cc_UC,0x09595c
095886  LAB_095886: movb RL6,#0x2
095888  movb 0xce03,RL6
09588c  movb RL1,#0x40
095890  movb 0xcdff,RL1
095894  movb RL1,#0x1
095896  movb RL2,#0x1
095898  movb 0xcdb9,RL2
09589c  mov r3,r1
09589e  movb RL1,#0x2
0958a0  mov r12,r1
0958a2  mov r1,r3
0958a4  movbz r13,RL1
0958a6  movb [r13+#0xcdb9],RL6
0958aa  mov r1,r12
0958ac  jmpa cc_UC,0x09595c
0958b0  LAB_0958b0: movb RL6,#0x3
0958b2  movb 0xce03,RL6
0958b6  movb RL2,#0x40
0958ba  movb 0xcdff,RL2
0958be  movb RL3,0xce05
0958c2  orb RL3,#0xd0
0958c6  movb RL4,RL1
0958c8  addb RL1,#0x1
0958ca  movbz r12,RL4
0958cc  movb [r12+#0xcdb9],RL3
0958d0  movb RL3,0xce04
0958d4  orb RL3,#0xb0
0958d8  movb RL4,RL1
0958da  addb RL1,#0x1
0958dc  movbz r12,RL4
0958de  movb [r12+#0xcdb9],RL3
0958e2  movb RL3,0xce07
0958e6  orb RL3,#0xe0
0958ea  movb RL4,RL1
0958ec  addb RL1,#0x1
0958ee  movbz r12,RL4
0958f0  movb [r12+#0xcdb9],RL3
0958f4  movb RL3,0xce06
0958f8  orb RL3,#0xc0
0958fc  movb RL4,RL1
0958fe  addb RL1,#0x1
095900  movbz r12,RL4
095902  movb [r12+#0xcdb9],RL3
095906  movb RL3,0xce08
09590a  orb RL3,#0xf0
09590e  movb RL4,RL1
095910  addb RL1,#0x1
095912  movbz r12,RL4
095914  movb [r12+#0xcdb9],RL3
095918  jmpr cc_UC,0x09595c
09591a  LAB_09591a: movb RL6,#0x4
09591c  movb 0xce03,RL6
095920  movb RL2,#0x40
095924  movb 0xcdff,RL2
095928  movb RL3,0xce0a
09592c  orb RL3,#0xa0
095930  movb RL4,RL1
095932  addb RL1,#0x1
095934  movbz r12,RL4
095936  movb [r12+#0xcdb9],RL3
09593a  movb RL3,0xce09
09593e  bset r3.0x4
095940  movb RL4,RL1
095942  addb RL1,#0x1
095944  movbz r12,RL4
095946  movb [r12+#0xcdb9],RL3
09594a  movb RL3,0xce0b
09594e  orb RL3,#0x70
095952  movb RL4,RL1
095954  addb RL1,#0x1
095956  movbz r12,RL4
095958  movb [r12+#0xcdb9],RL3
09595c  LAB_09595c: movb RL6,0xcdff
095960  cmpb RL6,#0x30
095964  jmpr cc_EQ,0x095982
095966  movb RL6,0xcdff
09596a  cmpb RL6,#0x10
09596e  jmpr cc_EQ,0x095982
095970  movb RL6,0xce0a
095974  orb RL6,#0xa0
095978  movb RL2,RL1
09597a  addb RL1,#0x1
09597c  movbz r12,RL2
09597e  movb [r12+#0xcdb9],RL6
095982  LAB_095982: movb RL6,#0x1
095984  movb RL2,RL1
095986  addb RL1,#0x1
095988  movbz r12,RL2
09598a  movb [r12+#0xcdb9],RL6
09598e  movb 0xce02,RL1
095992  LAB_095992: mov 0xfdf2,0xff1e
095996  bset 0xfdea.0xc
095998  extr #0x1
09599a  bfldl 0xff68,#0x80,#0x80
09599e  LAB_09599e: mov r6,[r0+]
0959a0  rets
*/
