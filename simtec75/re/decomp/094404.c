// io_odrvA_init @ 094404  (616 bytes)

/* WARNING: Removing unreachable block (ram,0x094610) */
/* Start-up of output driver chip A on the SPI bus: masks FDEC, F926 and F928 = 0xFFFF, clears the
   diagnosis words F910 to F91E, copies the configuration nibbles 05 0A 0A 0A 0F 0F 00 0F from
   program table 0x9371A into CDCF to CDD6 and builds the read-back it expects (F92A/F92C/F92E).
   Then it sends the first frame (FD92.13 = 1, 09466c) and waits at most 0xBB T1 ticks (1 ms) for
   it. Transfer error: CDC8 = 1. Otherwise it stores the chip identification F90E and compares the
   configuration once (094e96, 094f2a) */

void io_odrvA_init(void)

{
  ushort uVar1;
  
  v_odrvA_diag_ok = 0xffff;
  DAT_00f926 = 0xffff;
  DAT_00f928 = 0xffff;
  v_odrvA_diag00 = 0;
  DAT_00f91a = 0;
  v_odrvA_diag01 = 0;
  DAT_00f916 = 0;
  v_odrvA_diag10 = 0;
  DAT_00f91e = 0;
  DAT_00f910 = 0;
  DAT_00f912 = 0;
  DAT_00cdcf = (byte)prog_odrvA_cfg & 0xf;
  DAT_00cdd0 = prog_odrvA_cfg._1_1_ & 0xf;
  DAT_00cdd1 = (byte)USHORT_09371c & 0xf;
  DAT_00cdd2 = USHORT_09371c._1_1_ & 0xf;
  DAT_00cdd3 = (byte)USHORT_09371e & 0xf;
  DAT_00f92a = (DAT_00cdd3 & 8) << 3 | (DAT_00cdd3 & 8) << 1 | DAT_00cdd3 & 4 |
               (DAT_00cdd3 & 4) >> 2 | (((ushort)DAT_00cdd2 << 4 | (ushort)DAT_00cdd1) & 0x55) << 8
               | ((DAT_00cdd3 & 2) << 5 | (DAT_00cdd3 & 2) << 3 | (DAT_00cdd3 & 1) << 2 |
                 DAT_00cdd3 & 1) << 1 | (((ushort)DAT_00cdd0 << 4 | (ushort)DAT_00cdcf) & 0x55) << 9
  ;
  DAT_00f92c = (((ushort)DAT_00cdd2 << 4 | (ushort)DAT_00cdd1) & 0xaa) << 7 |
               (((ushort)DAT_00cdd0 << 4 | (ushort)DAT_00cdcf) & 0xaa) << 8;
  DAT_00cdd4 = USHORT_09371e._1_1_ & 0xf;
  DAT_00cdd5 = (byte)USHORT_093720 & 0xf;
  DAT_00cdd6 = USHORT_093720._1_1_ & 0xf;
  DAT_00f92e = (DAT_00cdd6 & 8) << 3 | (DAT_00cdd6 & 8) << 1 | DAT_00cdd6 & 4 |
               (DAT_00cdd6 & 4) >> 2 |
               ((DAT_00cdd5 & 8) << 3 | (DAT_00cdd5 & 4) << 2 | (DAT_00cdd5 & 2) << 1 |
               DAT_00cdd5 & 1) << 8 |
               ((DAT_00cdd6 & 2) << 5 | (DAT_00cdd6 & 2) << 3 | (DAT_00cdd6 & 1) << 2 |
               DAT_00cdd6 & 1) << 1 |
               ((DAT_00cdd4 & 8) << 3 | (DAT_00cdd4 & 4) << 2 | (DAT_00cdd4 & 2) << 1 |
               DAT_00cdd4 & 1) << 9;
  DAT_00cdca = 0x40;
  DAT_00cdce = 1;
  DAT_00cdc7 = 0;
  DAT_00fd92 = DAT_00fd92 | 0x2000;
  io_odrvA_frame();
  do {
  } while ((DAT_00fd92 & 0x2000) != 0);
  if (((v_spi_req & 0x20) == 0) && ((DAT_00fd92 & 0x2000) == 0)) {
    DAT_00f90e = CONCAT11(DAT_00cd90,DAT_00cd91);
    uVar1 = io_odrvA_cfg_check1(DAT_00cd93,DAT_00cd95,DAT_00cd96);
    DAT_00f910 = DAT_00f910 | uVar1;
    uVar1 = io_odrvA_cfg_check2(DAT_00cd98,DAT_00cd99);
    DAT_00f912 = DAT_00f912 | uVar1;
    return;
  }
  DAT_00cdc8 = 1;
  v_spi_req = v_spi_req & 0xffdf;
  DAT_00fd92 = DAT_00fd92 & 0xdfff;
  return;
}


/* ---- disassembly ----
094404  mov 0xfdec,0xff1e
094408  mov 0xf926,0xff1e
09440c  mov 0xf928,0xff1e
094410  mov 0xf918,0xff1c
094414  mov 0xf91a,0xff1c
094418  mov 0xf914,0xff1c
09441c  mov 0xf916,0xff1c
094420  mov 0xf91c,0xff1c
094424  mov 0xf91e,0xff1c
094428  mov 0xf910,0xff1c
09442c  mov 0xf912,0xff1c
094430  movb RL1,0xb71a
094434  andb RL1,#0xf
094438  movb 0xcdcf,RL1
09443c  movb RL1,0xb71b
094440  andb RL1,#0xf
094444  movb 0xcdd0,RL1
094448  movb RL1,0xb71c
09444c  andb RL1,#0xf
094450  movb 0xcdd1,RL1
094454  movb RL1,0xb71d
094458  andb RL1,#0xf
09445c  movb 0xcdd2,RL1
094460  movb RL1,0xb71e
094464  andb RL1,#0xf
094468  movb 0xcdd3,RL1
09446c  movb RL1,0xcdd3
094470  and r1,#0x8
094474  shl r1,#0x3
094476  movb RL2,0xcdd3
09447a  and r2,#0x8
09447e  shl r2,#0x1
094480  or r1,r2
094482  movb RL2,0xcdd3
094486  and r2,#0x4
094488  or r1,r2
09448a  movb RL2,0xcdd3
09448e  and r2,#0x4
094490  shr r2,#0x2
094492  or r1,r2
094494  movbz r12,0xcdd2
094498  shl r12,#0x4
09449a  movbz r13,0xcdd1
09449e  or r12,r13
0944a0  shl r12,#0x8
0944a2  or r1,r12
0944a4  and r1,#0x5555
0944a8  movb RL2,0xcdd3
0944ac  and r2,#0x2
0944ae  shl r2,#0x5
0944b0  movb RL3,0xcdd3
0944b4  and r3,#0x2
0944b6  shl r3,#0x3
0944b8  or r2,r3
0944ba  movb RL3,0xcdd3
0944be  and r3,#0x1
0944c0  shl r3,#0x2
0944c2  or r2,r3
0944c4  movb RL3,0xcdd3
0944c8  and r3,#0x1
0944ca  or r2,r3
0944cc  shl r2,#0x1
0944ce  movbz r12,0xcdd0
0944d2  shl r12,#0x4
0944d4  movbz r13,0xcdcf
0944d8  or r12,r13
0944da  shl r12,#0x9
0944dc  or r2,r12
0944de  and r2,#0xaaaa
0944e2  or r1,r2
0944e4  mov 0xf92a,r1
0944e8  movbz r12,0xcdd2
0944ec  shl r12,#0x4
0944ee  movbz r13,0xcdd1
0944f2  or r12,r13
0944f4  shl r12,#0x7
0944f6  and r12,#0x5555
0944fa  movbz r13,0xcdd0
0944fe  shl r13,#0x4
094500  movbz r14,0xcdcf
094504  or r13,r14
094506  shl r13,#0x8
094508  and r13,#0xaaaa
09450c  or r12,r13
09450e  mov 0xf92c,r12
094512  movb RL1,0xb71f
094516  andb RL1,#0xf
09451a  movb 0xcdd4,RL1
09451e  movb RL1,0xb720
094522  andb RL1,#0xf
094526  movb 0xcdd5,RL1
09452a  movb RL1,0xb721
09452e  andb RL1,#0xf
094532  movb 0xcdd6,RL1
094536  movb RL1,0xcdd6
09453a  and r1,#0x8
09453e  shl r1,#0x3
094540  movb RL2,0xcdd6
094544  and r2,#0x8
094548  shl r2,#0x1
09454a  or r1,r2
09454c  movb RL2,0xcdd6
094550  and r2,#0x4
094552  or r1,r2
094554  movb RL2,0xcdd6
094558  and r2,#0x4
09455a  shr r2,#0x2
09455c  or r1,r2
09455e  movb RL2,0xcdd5
094562  and r2,#0x8
094566  shl r2,#0x3
094568  movb RL3,0xcdd5
09456c  and r3,#0x4
09456e  shl r3,#0x2
094570  or r2,r3
094572  movb RL3,0xcdd5
094576  and r3,#0x2
094578  shl r3,#0x1
09457a  or r2,r3
09457c  movb RL3,0xcdd5
094580  and r3,#0x1
094582  or r2,r3
094584  shl r2,#0x8
094586  or r1,r2
094588  and r1,#0x5555
09458c  movb RL2,0xcdd6
094590  and r2,#0x2
094592  shl r2,#0x5
094594  movb RL3,0xcdd6
094598  and r3,#0x2
09459a  shl r3,#0x3
09459c  or r2,r3
09459e  movb RL3,0xcdd6
0945a2  and r3,#0x1
0945a4  shl r3,#0x2
0945a6  or r2,r3
0945a8  movb RL3,0xcdd6
0945ac  and r3,#0x1
0945ae  or r2,r3
0945b0  shl r2,#0x1
0945b2  movb RL3,0xcdd4
0945b6  and r3,#0x8
0945ba  shl r3,#0x3
0945bc  movb RL4,0xcdd4
0945c0  and r4,#0x4
0945c2  shl r4,#0x2
0945c4  or r3,r4
0945c6  movb RL4,0xcdd4
0945ca  and r4,#0x2
0945cc  shl r4,#0x1
0945ce  or r3,r4
0945d0  movb RL4,0xcdd4
0945d4  and r4,#0x1
0945d6  or r3,r4
0945d8  shl r3,#0x9
0945da  or r2,r3
0945dc  and r2,#0xaaaa
0945e0  or r1,r2
0945e2  mov 0xf92e,r1
0945e6  movb RL1,#0x40
0945ea  movb 0xcdca,RL1
0945ee  movb RL2,#0x1
0945f0  movb 0xcdce,RL2
0945f4  movb 0xcdc7,0xff1c
0945f8  bset 0xfd92.0xd
0945fa  calls 0x09466c
0945fe  mov r12,0xfe52
094602  jnb 0xfd92.0xd,0x094622
094606  mov r13,0xfe52
09460a  sub r13,r12
09460c  cmp r13,#0xbb
094610  jmpr cc_NC,0x094622
094612  LAB_094612: jnb 0xfd92.0xd,0x094622
094616  caseD_6f: mov r13,0xfe52
09461a  sub r13,r12
09461c  cmp r13,#0xbb
094620  jmpr cc_C,0x094612
094622  LAB_094622: jb 0xfdea.0x5,0x09462a
094626  jnb 0xfd92.0xd,0x094636
09462a  LAB_09462a: movb RL1,#0x1
09462c  movb 0xcdc8,RL1
094630  bclr 0xfdea.0x5
094632  bclr 0xfd92.0xd
094634  rets
094636  LAB_094636: movbz r12,0xcd90
09463a  shl r12,#0x8
09463c  movbz r13,0xcd91
094640  or r12,r13
094642  mov 0xf90e,r12
094646  movbz r12,0xcd93
09464a  movbz r13,0xcd95
09464e  movbz r14,0xcd96
094652  calls 0x094e96
094656  or 0xf910,r4
09465a  movbz r12,0xcd98
09465e  movbz r13,0xcd99
094662  calls 0x094f2a
094666  or 0xf912,r4
09466a  rets
*/
