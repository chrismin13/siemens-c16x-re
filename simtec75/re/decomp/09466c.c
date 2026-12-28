// io_odrvA_frame @ 09466c  (1864 bytes)

/* Reads the last answer of driver chip A and sends the next frame. Status goes to 094db4; the new
   frame holds the 16 outputs of FDCA as commands 0x2x (bits 0 to 3), 0x3x (4 to 7), 0x4x (8 to 11)
   and 0x5x (12 to 15), then a 0x90 command and the configuration. A pending bit in FDCE (set by
   0daed8) sends that one output inverted and then back in the same frame, a short test pulse, and
   is cleared at 094c00. The cyclic configuration re-check never runs: CDCA is only ever written
   0x40 and CDC7 only 0. Starts the transfer with FDEA.13 and a software CC20 interrupt (0a1722) */

void io_odrvA_frame(void)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  ushort uVar4;
  ushort uVar5;
  
  if (((v_spi_req & 0x20) != 0) || ((v_spi_req & 0x2000) != 0)) {
    DAT_00cdc8 = 1;
    PSW = PSW & 0xffbf | ((v_spi_req & 0x2000) >> 0xd) << 6;
    v_spi_req = v_spi_req & 0xffdf;
    goto LAB_094874;
  }
  if (DAT_00cdce == '\x01') goto LAB_094874;
  if (DAT_00cdce == '\x02') {
    DAT_00f90e = CONCAT11(DAT_00cd90,DAT_00cd91);
    goto LAB_094874;
  }
  if (DAT_00cdc9 == '\a') {
    io_odrvA_diag_decode(DAT_00cd91,DAT_00cd92,DAT_00cd93,DAT_00cd94,DAT_00cd90);
    io_odrvA_diag_decode(DAT_00cd95,DAT_00cd92,DAT_00cd93,DAT_00cd94,DAT_00cd90);
  }
  else if (DAT_00cdc9 == '\b') {
    io_odrvA_diag_decode(DAT_00cd92,DAT_00cd91,DAT_00cd93,DAT_00cd94,DAT_00cd90);
    io_odrvA_diag_decode(DAT_00cd92,DAT_00cd95,DAT_00cd93,DAT_00cd94,DAT_00cd90);
  }
  else if (DAT_00cdc9 == '\t') {
    io_odrvA_diag_decode(DAT_00cd92,DAT_00cd93,DAT_00cd91,DAT_00cd94,DAT_00cd90);
    io_odrvA_diag_decode(DAT_00cd92,DAT_00cd93,DAT_00cd95,DAT_00cd94,DAT_00cd90);
  }
  else if (DAT_00cdc9 == '\n') {
    io_odrvA_diag_decode(DAT_00cd92,DAT_00cd93,DAT_00cd94,DAT_00cd91,DAT_00cd90);
    io_odrvA_diag_decode(DAT_00cd92,DAT_00cd93,DAT_00cd94,DAT_00cd95,DAT_00cd90);
  }
  else {
    io_odrvA_diag_decode(DAT_00cd91,DAT_00cd92,DAT_00cd93,DAT_00cd94,DAT_00cd90);
  }
  if (DAT_00cdce == '\x03') {
    if (DAT_00cdc9 == '\x06') {
      uVar4 = io_odrvA_cfg_check1(DAT_00cd96,DAT_00cd98,DAT_00cd99);
      DAT_00f910 = DAT_00f910 | uVar4;
      DAT_00cdcb = (undefined1)((short)~(ushort)DAT_00cd9a >> 4);
    }
    else {
      uVar4 = io_odrvA_cfg_check1(DAT_00cd97,DAT_00cd99,DAT_00cd9a);
      DAT_00f910 = DAT_00f910 | uVar4;
      DAT_00cdcb = (undefined1)((short)~(ushort)DAT_00cd9b >> 4);
    }
    goto LAB_094874;
  }
  if (DAT_00cdce == '\x04') {
    if (DAT_00cdc9 == '\x06') {
      uVar4 = io_odrvA_cfg_check2(DAT_00cd96,DAT_00cd97);
      DAT_00f912 = DAT_00f912 | uVar4;
LAB_09484a:
      DAT_00cdcb = (undefined1)((short)~(ushort)DAT_00cd95 >> 4);
      goto LAB_094874;
    }
    uVar4 = io_odrvA_cfg_check2(DAT_00cd97,DAT_00cd98);
    DAT_00f912 = DAT_00f912 | uVar4;
  }
  else if (DAT_00cdc9 == '\x06') goto LAB_09484a;
  DAT_00cdcb = (undefined1)((short)~(ushort)DAT_00cd96 >> 4);
LAB_094874:
  DAT_00f924 = DAT_00f922;
  DAT_00f922 = v_odrvA_out;
  DAT_00cdcc = 0;
  if (DAT_00cdc7 == '\0') {
    bVar3 = (byte)(v_odrvA_out >> 8);
    if ((DAT_00fd92 & 0x2000) == 0) {
      DAT_00cdce = '\x05';
      if (v_odrvA_toggle == 0) {
        DAT_00cdc9 = '\x06';
        DAT_00cd9e = (byte)v_odrvA_out & 0xf | 0x20;
        DAT_00cd9f = (byte)v_odrvA_out >> 4 | 0x30;
        DAT_00cda0 = bVar3 & 0xf | 0x40;
        DAT_00cda1 = bVar3 >> 4 | 0x50;
        bVar3 = 5;
      }
      else {
        bVar3 = io_prior4(v_odrvA_toggle);
        uVar4 = 0x8000 >> (ushort)bVar3;
        if ((v_odrvA_out & uVar4) == 0) {
          uVar5 = v_odrvA_out | uVar4;
        }
        else {
          uVar5 = v_odrvA_out & ~uVar4;
        }
        bVar1 = (byte)(v_odrvA_out >> 8);
        if ((bVar3 < 0x10) && (0xb < bVar3)) {
          DAT_00cdc9 = '\a';
          DAT_00cd9e = (byte)uVar5 & 0xf | 0x20;
          DAT_00cd9f = (byte)v_odrvA_out >> 4 | 0x30;
          DAT_00cda0 = bVar1 & 0xf | 0x40;
          DAT_00cda1 = bVar1 >> 4 | 0x50;
          DAT_00cda2 = (byte)v_odrvA_out & 0xf | 0x20;
        }
        else if ((bVar3 < 0xc) && (7 < bVar3)) {
          DAT_00cdc9 = '\b';
          DAT_00cd9e = (byte)((uVar5 & 0xff) >> 4) | 0x30;
          DAT_00cd9f = (byte)v_odrvA_out & 0xf | 0x20;
          DAT_00cda0 = bVar1 & 0xf | 0x40;
          DAT_00cda1 = bVar1 >> 4 | 0x50;
          DAT_00cda2 = (byte)v_odrvA_out >> 4 | 0x30;
        }
        else {
          bVar2 = (byte)(uVar5 >> 8);
          if ((bVar3 < 8) && (3 < bVar3)) {
            DAT_00cdc9 = '\t';
            DAT_00cd9e = bVar2 & 0xf | 0x40;
            DAT_00cd9f = (byte)v_odrvA_out & 0xf | 0x20;
            DAT_00cda0 = (byte)v_odrvA_out >> 4 | 0x30;
            DAT_00cda1 = bVar1 >> 4 | 0x50;
            DAT_00cda2 = bVar1 & 0xf | 0x40;
          }
          else {
            DAT_00cdc9 = '\n';
            DAT_00cd9e = bVar2 >> 4 | 0x50;
            DAT_00cd9f = (byte)v_odrvA_out & 0xf | 0x20;
            DAT_00cda0 = (byte)v_odrvA_out >> 4 | 0x30;
            DAT_00cda1 = bVar1 & 0xf | 0x40;
            DAT_00cda2 = bVar1 >> 4 | 0x50;
          }
        }
        bVar3 = 6;
        v_odrvA_toggle = v_odrvA_toggle & ~uVar4;
      }
      DAT_00cd9d = 0x90;
      if (DAT_00cdca == '\x10') {
        DAT_00cdce = '\x02';
        DAT_00cdca = '@';
        DAT_00cd9d = 1;
        bVar3 = 2;
        DAT_00cd9e = 2;
      }
      else if (DAT_00cdca == ' ') {
        DAT_00cdce = '\x03';
        DAT_00cdca = '@';
        (&DAT_00cd9d)[bVar3] = DAT_00cdd0 | 0xd0;
        (&DAT_00cd9d)[(byte)(bVar3 + 1)] = DAT_00cdcf | 0xb0;
        (&DAT_00cd9d)[(byte)(bVar3 + 2)] = DAT_00cdd2 | 0xe0;
        bVar1 = bVar3 + 4;
        (&DAT_00cd9d)[(byte)(bVar3 + 3)] = DAT_00cdd1 | 0xc0;
        bVar3 = bVar3 + 5;
        (&DAT_00cd9d)[bVar1] = DAT_00cdd3 | 0xf0;
      }
      else if (DAT_00cdca == '0') {
        DAT_00cdce = '\x04';
        DAT_00cdca = '@';
        (&DAT_00cd9d)[bVar3] = DAT_00cdd5 | 0xa0;
        bVar1 = bVar3 + 2;
        (&DAT_00cd9d)[(byte)(bVar3 + 1)] = DAT_00cdd4 | 0x10;
        bVar3 = bVar3 + 3;
        (&DAT_00cd9d)[bVar1] = DAT_00cdd6 | 0x70;
      }
      if ((DAT_00cdca != '0') && (DAT_00cdca != '\x10')) {
        (&DAT_00cd9d)[bVar3] = DAT_00cdd5 | 0xa0;
        bVar3 = bVar3 + 1;
      }
      DAT_00cdcd = bVar3 + 1;
      (&DAT_00cd9d)[bVar3] = 1;
    }
    else {
      DAT_00cdca = '@';
      DAT_00cdcd = '\x0e';
      DAT_00cd9d = 1;
      DAT_00cd9e = 2;
      DAT_00cd9f = DAT_00cdd0 | 0xd0;
      DAT_00cda0 = DAT_00cdcf | 0xb0;
      DAT_00cda1 = DAT_00cdd2 | 0xe0;
      DAT_00cda2 = DAT_00cdd1 | 0xc0;
      DAT_00cda3 = DAT_00cdd3 | 0xf0;
      DAT_00cda4 = DAT_00cdd5 | 0xa0;
      DAT_00cda5 = DAT_00cdd4 | 0x10;
      DAT_00cda6 = DAT_00cdd6 | 0x70;
      DAT_00cda7 = (byte)v_odrvA_out & 0xf | 0x20;
      DAT_00cda8 = (byte)v_odrvA_out >> 4 | 0x30;
      DAT_00cda9 = bVar3 & 0xf | 0x40;
      DAT_00cdaa = bVar3 >> 4 | 0x50;
      DAT_00cdcc = 1;
    }
    v_odrvA_diag_ok = 0xffff;
    v_spi_req = v_spi_req | 0x2000;
    T6IC = T6IC & 0xff7f | 0x80;
  }
  else {
    DAT_00cdce = '\x01';
  }
  return;
}


/* ---- disassembly ----
09466c  mov [-r0],r6
09466e  jb 0xfdea.0x5,0x094676
094672  jnb 0xfdea.0xd,0x094686
094676  LAB_094676: movb RL6,#0x1
094678  movb 0xcdc8,RL6
09467c  bmov 0xff10.0x6,0xfdea.0xd
094680  bclr 0xfdea.0x5
094682  jmpa cc_UC,0x094874
094686  LAB_094686: movb RL6,0xcdce
09468a  cmpb RL6,#0x1
09468c  jmpa cc_EQ,0x094874
094690  movb RL6,0xcdce
094694  cmpb RL6,#0x2
094696  jmpr cc_NE,0x0946ac
094698  movbz r6,0xcd90
09469c  shl r6,#0x8
09469e  movbz r12,0xcd91
0946a2  or r6,r12
0946a4  mov 0xf90e,r6
0946a8  jmpa cc_UC,0x094874
0946ac  LAB_0946ac: movb RL6,0xcdc9
0946b0  cmpb RL6,#0x7
0946b2  jmpr cc_EQ,0x0946ce
0946b4  cmpb RL6,#0x8
0946b8  jmpr cc_EQ,0x094708
0946ba  cmpb RL6,#0x9
0946be  jmpa cc_EQ,0x094742
0946c2  cmpb RL6,#0xa
0946c6  jmpa cc_EQ,0x09477a
0946ca  jmpa cc_UC,0x0947b2
0946ce  LAB_0946ce: movbz r6,0xcd90
0946d2  mov [-r0],r6
0946d4  movbz r12,0xcd91
0946d8  movbz r13,0xcd92
0946dc  movbz r14,0xcd93
0946e0  movbz r15,0xcd94
0946e4  calls 0x094db4
0946e8  movbz r6,0xcd90
0946ec  mov [r0],r6
0946ee  movbz r12,0xcd95
0946f2  movbz r13,0xcd92
0946f6  movbz r14,0xcd93
0946fa  movbz r15,0xcd94
0946fe  calls 0x094db4
094702  add r0,#0x2
094704  jmpa cc_UC,0x0947ce
094708  LAB_094708: movbz r6,0xcd90
09470c  mov [-r0],r6
09470e  movbz r12,0xcd92
094712  movbz r13,0xcd91
094716  movbz r14,0xcd93
09471a  movbz r15,0xcd94
09471e  calls 0x094db4
094722  movbz r6,0xcd90
094726  mov [r0],r6
094728  movbz r12,0xcd92
09472c  movbz r13,0xcd95
094730  movbz r14,0xcd93
094734  movbz r15,0xcd94
094738  calls 0x094db4
09473c  add r0,#0x2
09473e  jmpa cc_UC,0x0947ce
094742  LAB_094742: movbz r6,0xcd90
094746  mov [-r0],r6
094748  movbz r12,0xcd92
09474c  movbz r13,0xcd93
094750  movbz r14,0xcd91
094754  movbz r15,0xcd94
094758  calls 0x094db4
09475c  movbz r6,0xcd90
094760  mov [r0],r6
094762  movbz r12,0xcd92
094766  movbz r13,0xcd93
09476a  movbz r14,0xcd95
09476e  movbz r15,0xcd94
094772  calls 0x094db4
094776  add r0,#0x2
094778  jmpr cc_UC,0x0947ce
09477a  LAB_09477a: movbz r6,0xcd90
09477e  mov [-r0],r6
094780  movbz r12,0xcd92
094784  movbz r13,0xcd93
094788  movbz r14,0xcd94
09478c  movbz r15,0xcd91
094790  calls 0x094db4
094794  movbz r6,0xcd90
094798  mov [r0],r6
09479a  movbz r12,0xcd92
09479e  movbz r13,0xcd93
0947a2  movbz r14,0xcd94
0947a6  movbz r15,0xcd95
0947aa  calls 0x094db4
0947ae  add r0,#0x2
0947b0  jmpr cc_UC,0x0947ce
0947b2  LAB_0947b2: movbz r6,0xcd90
0947b6  mov [-r0],r6
0947b8  movbz r12,0xcd91
0947bc  movbz r13,0xcd92
0947c0  movbz r14,0xcd93
0947c4  movbz r15,0xcd94
0947c8  calls 0x094db4
0947cc  add r0,#0x2
0947ce  LAB_0947ce: movb RL6,0xcdce
0947d2  cmpb RL6,#0x3
0947d4  jmpr cc_EQ,0x0947dc
0947d6  cmpb RL6,#0x4
0947d8  jmpr cc_EQ,0x094828
0947da  jmpr cc_UC,0x094842
0947dc  LAB_0947dc: movb RL6,0xcdc9
0947e0  cmpb RL6,#0x6
0947e2  jmpr cc_NE,0x094806
0947e4  movbz r12,0xcd96
0947e8  movbz r13,0xcd98
0947ec  movbz r14,0xcd99
0947f0  calls 0x094e96
0947f4  or 0xf910,r4
0947f8  movbz r6,0xcd9a
0947fc  cpl r6
0947fe  ashr r6,#0x4
094800  movb 0xcdcb,RL6
094804  jmpr cc_UC,0x094874
094806  LAB_094806: movbz r12,0xcd97
09480a  movbz r13,0xcd99
09480e  movbz r14,0xcd9a
094812  calls 0x094e96
094816  or 0xf910,r4
09481a  movbz r6,0xcd9b
09481e  cpl r6
094820  ashr r6,#0x4
094822  movb 0xcdcb,RL6
094826  jmpr cc_UC,0x094874
094828  LAB_094828: movb RL6,0xcdc9
09482c  cmpb RL6,#0x6
09482e  jmpr cc_NE,0x094858
094830  movbz r12,0xcd96
094834  movbz r13,0xcd97
094838  calls 0x094f2a
09483c  or 0xf912,r4
094840  jmpr cc_UC,0x09484a
094842  LAB_094842: movb RL6,0xcdc9
094846  cmpb RL6,#0x6
094848  jmpr cc_NE,0x094868
09484a  LAB_09484a: movbz r6,0xcd95
09484e  cpl r6
094850  ashr r6,#0x4
094852  movb 0xcdcb,RL6
094856  jmpr cc_UC,0x094874
094858  LAB_094858: movbz r12,0xcd97
09485c  movbz r13,0xcd98
094860  calls 0x094f2a
094864  or 0xf912,r4
094868  LAB_094868: movbz r6,0xcd96
09486c  cpl r6
09486e  ashr r6,#0x4
094870  movb 0xcdcb,RL6
094874  LAB_094874: mov r6,0xf922
094878  mov 0xf924,r6
09487c  mov r6,0xfdca
094880  mov 0xf922,r6
094884  movb 0xcdcc,0xff1c
094888  movb RL6,0xcdc7
09488c  cmpb RL6,#0x0
09488e  jmpr cc_EQ,0x09489a
094890  movb RL6,#0x1
094892  movb 0xcdce,RL6
094896  jmpa cc_UC,0x094db0
09489a  LAB_09489a: jnb 0xfd92.0xd,0x094966
09489e  movb RL6,#0x40
0948a2  movb 0xcdca,RL6
0948a6  movb RL1,#0xe
0948a8  movb 0xcdcd,RL1
0948ac  movb RL2,#0x1
0948ae  movb 0xcd9d,RL2
0948b2  movb RL3,#0x2
0948b4  movb 0xcd9e,RL3
0948b8  movb RL4,0xcdd0
0948bc  orb RL4,#0xd0
0948c0  movb 0xcd9f,RL4
0948c4  movb RL4,0xcdcf
0948c8  orb RL4,#0xb0
0948cc  movb 0xcda0,RL4
0948d0  movb RL4,0xcdd2
0948d4  orb RL4,#0xe0
0948d8  movb 0xcda1,RL4
0948dc  movb RL4,0xcdd1
0948e0  orb RL4,#0xc0
0948e4  movb 0xcda2,RL4
0948e8  movb RL4,0xcdd3
0948ec  orb RL4,#0xf0
0948f0  movb 0xcda3,RL4
0948f4  movb RL4,0xcdd5
0948f8  orb RL4,#0xa0
0948fc  movb 0xcda4,RL4
094900  movb RL4,0xcdd4
094904  bset r4.0x4
094906  movb 0xcda5,RL4
09490a  movb RL4,0xcdd6
09490e  orb RL4,#0x70
094912  movb 0xcda6,RL4
094916  movb RL4,0xfdca
09491a  andb RL4,#0xf
09491e  bset r4.0x5
094920  movb 0xcda7,RL4
094924  movb RL4,0xfdca
094928  movbz r4,RL4
09492a  shr r4,#0x4
09492c  andb RL4,#0xf
094930  orb RL4,#0x30
094934  movb 0xcda8,RL4
094938  mov r12,0xfdca
09493c  shr r12,#0x8
09493e  and r12,#0xf
094942  bset r12.0x6
094944  mov r4,r12
094946  movb 0xcda9,RL4
09494a  mov r12,0xfdca
09494e  shr r12,#0xc
094950  and r12,#0xf
094954  or r12,#0x50
094958  mov r4,r12
09495a  movb 0xcdaa,RL4
09495e  movb 0xcdcc,RL2
094962  jmpa cc_UC,0x094da4
094966  LAB_094966: movb RL6,#0x5
094968  movb 0xcdce,RL6
09496c  mov r12,0xfdce
094970  cmp r12,#0x0
094972  jmpa cc_EQ,0x094c06
094976  mov r12,0xfdce
09497a  calls 0x094fe8
09497e  movb RL6,RL4
094980  movbz r12,RL6
094982  mov r13,#0x8000
094986  shr r13,r12
094988  mov r12,0xfdca
09498c  mov r14,r12
09498e  and r14,r13
094990  jmpr cc_EQ,0x09499a
094992  mov r14,r13
094994  cpl r14
094996  and r12,r14
094998  jmpr cc_UC,0x09499c
09499a  LAB_09499a: or r12,r13
09499c  LAB_09499c: cmpb RL6,#0xf
0949a0  jmpa cc_UGT,0x094a38
0949a4  cmpb RL6,#0xb
0949a8  jmpa cc_ULE,0x094a38
0949ac  movb RL6,#0x7
0949ae  movb 0xcdc9,RL6
0949b2  movb RL1,#0x1
0949b4  movb RL2,#0x90
0949b8  movb 0xcd9d,RL2
0949bc  mov r3,r12
0949be  andb RL3,#0xf
0949c2  bset r3.0x5
0949c4  mov r4,r1
0949c6  movb RL1,#0x2
0949c8  mov r12,r1
0949ca  mov r1,r4
0949cc  movbz r14,RL1
0949ce  movb [r14+#0xcd9d],RL3
0949d2  mov r1,r12
0949d4  movb RL3,0xfdca
0949d8  movbz r3,RL3
0949da  shr r3,#0x4
0949dc  andb RL3,#0xf
0949e0  orb RL3,#0x30
0949e4  movb RL4,RL1
0949e6  addb RL1,#0x1
0949e8  movbz r12,RL4
0949ea  movb [r12+#0xcd9d],RL3
0949ee  mov r12,0xfdca
0949f2  shr r12,#0x8
0949f4  and r12,#0xf
0949f8  bset r12.0x6
0949fa  mov r3,r12
0949fc  movb RL4,RL1
0949fe  addb RL1,#0x1
094a00  movbz r12,RL4
094a02  movb [r12+#0xcd9d],RL3
094a06  mov r12,0xfdca
094a0a  shr r12,#0xc
094a0c  and r12,#0xf
094a10  or r12,#0x50
094a14  mov r3,r12
094a16  movb RL4,RL1
094a18  addb RL1,#0x1
094a1a  movbz r12,RL4
094a1c  movb [r12+#0xcd9d],RL3
094a20  movb RL3,0xfdca
094a24  andb RL3,#0xf
094a28  bset r3.0x5
094a2a  movb RL4,RL1
094a2c  addb RL1,#0x1
094a2e  movbz r12,RL4
094a30  movb [r12+#0xcd9d],RL3
094a34  jmpa cc_UC,0x094bfe
094a38  LAB_094a38: cmpb RL6,#0xb
094a3c  jmpa cc_UGT,0x094ad8
094a40  cmpb RL6,#0x7
094a42  jmpa cc_ULE,0x094ad8
094a46  movb RL6,#0x8
094a48  movb 0xcdc9,RL6
094a4c  movb RL1,#0x1
094a4e  movb RL2,#0x90
094a52  movb 0xcd9d,RL2
094a56  mov r3,r12
094a58  movbz r3,RL3
094a5a  shr r3,#0x4
094a5c  andb RL3,#0xf
094a60  orb RL3,#0x30
094a64  mov r4,r1
094a66  movb RL1,#0x2
094a68  mov r12,r1
094a6a  mov r1,r4
094a6c  movbz r14,RL1
094a6e  movb [r14+#0xcd9d],RL3
094a72  mov r1,r12
094a74  movb RL3,0xfdca
094a78  andb RL3,#0xf
094a7c  bset r3.0x5
094a7e  movb RL4,RL1
094a80  addb RL1,#0x1
094a82  movbz r12,RL4
094a84  movb [r12+#0xcd9d],RL3
094a88  mov r12,0xfdca
094a8c  shr r12,#0x8
094a8e  and r12,#0xf
094a92  bset r12.0x6
094a94  mov r3,r12
094a96  movb RL4,RL1
094a98  addb RL1,#0x1
094a9a  movbz r12,RL4
094a9c  movb [r12+#0xcd9d],RL3
094aa0  mov r12,0xfdca
094aa4  shr r12,#0xc
094aa6  and r12,#0xf
094aaa  or r12,#0x50
094aae  mov r3,r12
094ab0  movb RL4,RL1
094ab2  addb RL1,#0x1
094ab4  movbz r12,RL4
094ab6  movb [r12+#0xcd9d],RL3
094aba  movb RL3,0xfdca
094abe  movbz r3,RL3
094ac0  shr r3,#0x4
094ac2  andb RL3,#0xf
094ac6  orb RL3,#0x30
094aca  movb RL4,RL1
094acc  addb RL1,#0x1
094ace  movbz r12,RL4
094ad0  movb [r12+#0xcd9d],RL3
094ad4  jmpa cc_UC,0x094bfe
094ad8  LAB_094ad8: cmpb RL6,#0x7
094ada  jmpa cc_UGT,0x094b72
094ade  cmpb RL6,#0x3
094ae0  jmpa cc_ULE,0x094b72
094ae4  movb RL6,#0x9
094ae6  movb 0xcdc9,RL6
094aea  movb RL1,#0x1
094aec  movb RL2,#0x90
094af0  movb 0xcd9d,RL2
094af4  shr r12,#0x8
094af6  and r12,#0xf
094afa  bset r12.0x6
094afc  mov r3,r12
094afe  mov r4,r1
094b00  movb RL1,#0x2
094b02  mov r12,r1
094b04  mov r1,r4
094b06  movbz r14,RL1
094b08  movb [r14+#0xcd9d],RL3
094b0c  mov r1,r12
094b0e  movb RL3,0xfdca
094b12  andb RL3,#0xf
094b16  bset r3.0x5
094b18  movb RL4,RL1
094b1a  addb RL1,#0x1
094b1c  movbz r12,RL4
094b1e  movb [r12+#0xcd9d],RL3
094b22  movb RL3,0xfdca
094b26  movbz r3,RL3
094b28  shr r3,#0x4
094b2a  andb RL3,#0xf
094b2e  orb RL3,#0x30
094b32  movb RL4,RL1
094b34  addb RL1,#0x1
094b36  movbz r12,RL4
094b38  movb [r12+#0xcd9d],RL3
094b3c  mov r12,0xfdca
094b40  shr r12,#0xc
094b42  and r12,#0xf
094b46  or r12,#0x50
094b4a  mov r3,r12
094b4c  movb RL4,RL1
094b4e  addb RL1,#0x1
094b50  movbz r12,RL4
094b52  movb [r12+#0xcd9d],RL3
094b56  mov r12,0xfdca
094b5a  shr r12,#0x8
094b5c  and r12,#0xf
094b60  bset r12.0x6
094b62  mov r3,r12
094b64  movb RL4,RL1
094b66  addb RL1,#0x1
094b68  movbz r12,RL4
094b6a  movb [r12+#0xcd9d],RL3
094b6e  jmpa cc_UC,0x094bfe
094b72  LAB_094b72: movb RL6,#0xa
094b74  movb 0xcdc9,RL6
094b78  movb RL1,#0x1
094b7a  movb RL2,#0x90
094b7e  movb 0xcd9d,RL2
094b82  shr r12,#0xc
094b84  and r12,#0xf
094b88  or r12,#0x50
094b8c  mov r3,r12
094b8e  mov r4,r1
094b90  movb RL1,#0x2
094b92  mov r12,r1
094b94  mov r1,r4
094b96  movbz r14,RL1
094b98  movb [r14+#0xcd9d],RL3
094b9c  mov r1,r12
094b9e  movb RL3,0xfdca
094ba2  andb RL3,#0xf
094ba6  bset r3.0x5
094ba8  movb RL4,RL1
094baa  addb RL1,#0x1
094bac  movbz r12,RL4
094bae  movb [r12+#0xcd9d],RL3
094bb2  movb RL3,0xfdca
094bb6  movbz r3,RL3
094bb8  shr r3,#0x4
094bba  andb RL3,#0xf
094bbe  orb RL3,#0x30
094bc2  movb RL4,RL1
094bc4  addb RL1,#0x1
094bc6  movbz r12,RL4
094bc8  movb [r12+#0xcd9d],RL3
094bcc  mov r12,0xfdca
094bd0  shr r12,#0x8
094bd2  and r12,#0xf
094bd6  bset r12.0x6
094bd8  mov r3,r12
094bda  movb RL4,RL1
094bdc  addb RL1,#0x1
094bde  movbz r12,RL4
094be0  movb [r12+#0xcd9d],RL3
094be4  mov r12,0xfdca
094be8  shr r12,#0xc
094bea  and r12,#0xf
094bee  or r12,#0x50
094bf2  mov r3,r12
094bf4  movb RL4,RL1
094bf6  addb RL1,#0x1
094bf8  movbz r12,RL4
094bfa  movb [r12+#0xcd9d],RL3
094bfe  LAB_094bfe: cpl r13
094c00  and 0xfdce,r13
094c04  jmpr cc_UC,0x094c7c
094c06  LAB_094c06: movb RL6,#0x6
094c08  movb 0xcdc9,RL6
094c0c  movb RL1,#0x1
094c0e  movb RL2,#0x90
094c12  movb 0xcd9d,RL2
094c16  movb RL3,0xfdca
094c1a  andb RL3,#0xf
094c1e  bset r3.0x5
094c20  mov r4,r1
094c22  movb RL1,#0x2
094c24  mov r12,r1
094c26  mov r1,r4
094c28  movbz r13,RL1
094c2a  movb [r13+#0xcd9d],RL3
094c2e  mov r1,r12
094c30  movb RL3,0xfdca
094c34  movbz r3,RL3
094c36  shr r3,#0x4
094c38  andb RL3,#0xf
094c3c  orb RL3,#0x30
094c40  movb RL4,RL1
094c42  addb RL1,#0x1
094c44  movbz r12,RL4
094c46  movb [r12+#0xcd9d],RL3
094c4a  mov r12,0xfdca
094c4e  shr r12,#0x8
094c50  and r12,#0xf
094c54  bset r12.0x6
094c56  mov r3,r12
094c58  movb RL4,RL1
094c5a  addb RL1,#0x1
094c5c  movbz r12,RL4
094c5e  movb [r12+#0xcd9d],RL3
094c62  mov r12,0xfdca
094c66  shr r12,#0xc
094c68  and r12,#0xf
094c6c  or r12,#0x50
094c70  mov r3,r12
094c72  movb RL4,RL1
094c74  addb RL1,#0x1
094c76  movbz r12,RL4
094c78  movb [r12+#0xcd9d],RL3
094c7c  LAB_094c7c: movb RL6,0xcdca
094c80  cmpb RL6,#0x10
094c84  jmpr cc_EQ,0x094c98
094c86  cmpb RL6,#0x20
094c8a  jmpr cc_EQ,0x094cc2
094c8c  cmpb RL6,#0x30
094c90  jmpa cc_EQ,0x094d2c
094c94  jmpa cc_UC,0x094d6e
094c98  LAB_094c98: movb RL6,#0x2
094c9a  movb 0xcdce,RL6
094c9e  movb RL1,#0x40
094ca2  movb 0xcdca,RL1
094ca6  movb RL1,#0x1
094ca8  movb RL2,#0x1
094caa  movb 0xcd9d,RL2
094cae  mov r3,r1
094cb0  movb RL1,#0x2
094cb2  mov r12,r1
094cb4  mov r1,r3
094cb6  movbz r13,RL1
094cb8  movb [r13+#0xcd9d],RL6
094cbc  mov r1,r12
094cbe  jmpa cc_UC,0x094d6e
094cc2  LAB_094cc2: movb RL6,#0x3
094cc4  movb 0xcdce,RL6
094cc8  movb RL2,#0x40
094ccc  movb 0xcdca,RL2
094cd0  movb RL3,0xcdd0
094cd4  orb RL3,#0xd0
094cd8  movb RL4,RL1
094cda  addb RL1,#0x1
094cdc  movbz r12,RL4
094cde  movb [r12+#0xcd9d],RL3
094ce2  movb RL3,0xcdcf
094ce6  orb RL3,#0xb0
094cea  movb RL4,RL1
094cec  addb RL1,#0x1
094cee  movbz r12,RL4
094cf0  movb [r12+#0xcd9d],RL3
094cf4  movb RL3,0xcdd2
094cf8  orb RL3,#0xe0
094cfc  movb RL4,RL1
094cfe  addb RL1,#0x1
094d00  movbz r12,RL4
094d02  movb [r12+#0xcd9d],RL3
094d06  movb RL3,0xcdd1
094d0a  orb RL3,#0xc0
094d0e  movb RL4,RL1
094d10  addb RL1,#0x1
094d12  movbz r12,RL4
094d14  movb [r12+#0xcd9d],RL3
094d18  movb RL3,0xcdd3
094d1c  orb RL3,#0xf0
094d20  movb RL4,RL1
094d22  addb RL1,#0x1
094d24  movbz r12,RL4
094d26  movb [r12+#0xcd9d],RL3
094d2a  jmpr cc_UC,0x094d6e
094d2c  LAB_094d2c: movb RL6,#0x4
094d2e  movb 0xcdce,RL6
094d32  movb RL2,#0x40
094d36  movb 0xcdca,RL2
094d3a  movb RL3,0xcdd5
094d3e  orb RL3,#0xa0
094d42  movb RL4,RL1
094d44  addb RL1,#0x1
094d46  movbz r12,RL4
094d48  movb [r12+#0xcd9d],RL3
094d4c  movb RL3,0xcdd4
094d50  bset r3.0x4
094d52  movb RL4,RL1
094d54  addb RL1,#0x1
094d56  movbz r12,RL4
094d58  movb [r12+#0xcd9d],RL3
094d5c  movb RL3,0xcdd6
094d60  orb RL3,#0x70
094d64  movb RL4,RL1
094d66  addb RL1,#0x1
094d68  movbz r12,RL4
094d6a  movb [r12+#0xcd9d],RL3
094d6e  LAB_094d6e: movb RL6,0xcdca
094d72  cmpb RL6,#0x30
094d76  jmpr cc_EQ,0x094d94
094d78  movb RL6,0xcdca
094d7c  cmpb RL6,#0x10
094d80  jmpr cc_EQ,0x094d94
094d82  movb RL6,0xcdd5
094d86  orb RL6,#0xa0
094d8a  movb RL2,RL1
094d8c  addb RL1,#0x1
094d8e  movbz r12,RL2
094d90  movb [r12+#0xcd9d],RL6
094d94  LAB_094d94: movb RL6,#0x1
094d96  movb RL2,RL1
094d98  addb RL1,#0x1
094d9a  movbz r12,RL2
094d9c  movb [r12+#0xcd9d],RL6
094da0  movb 0xcdcd,RL1
094da4  LAB_094da4: mov 0xfdec,0xff1e
094da8  bset 0xfdea.0xd
094daa  extr #0x1
094dac  bfldl 0xff68,#0x80,#0x80
094db0  LAB_094db0: mov r6,[r0+]
094db2  rets
*/
