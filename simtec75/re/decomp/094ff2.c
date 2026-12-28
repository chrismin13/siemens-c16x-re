// io_odrvB_init @ 094ff2  (616 bytes)

/* WARNING: Removing unreachable block (ram,0x0951fe) */
/* Start-up of output driver chip B: instruction for instruction the same as 094404 with its own
   RAM. Configuration nibbles 05 0A 0A 06 0F 03 07 0F from program table 0x93712, expected read-back
   F97E/F980/F982, busy flag FD96.2 and request FDEA.12 */

void io_odrvB_init(void)

{
  ushort uVar1;
  
  DAT_00fdf2 = 0xffff;
  DAT_00f97a = 0xffff;
  DAT_00f97c = 0xffff;
  DAT_00f96c = 0;
  DAT_00f96e = 0;
  DAT_00f968 = 0;
  DAT_00f96a = 0;
  DAT_00f970 = 0;
  DAT_00f972 = 0;
  DAT_00f964 = 0;
  DAT_00f966 = 0;
  DAT_00ce04 = (byte)prog_odrvB_cfg & 0xf;
  DAT_00ce05 = prog_odrvB_cfg._1_1_ & 0xf;
  DAT_00ce06 = (byte)USHORT_093714 & 0xf;
  DAT_00ce07 = USHORT_093714._1_1_ & 0xf;
  DAT_00ce08 = (byte)USHORT_093716 & 0xf;
  DAT_00f97e = (DAT_00ce08 & 8) << 3 | (DAT_00ce08 & 8) << 1 | DAT_00ce08 & 4 |
               (DAT_00ce08 & 4) >> 2 | (((ushort)DAT_00ce07 << 4 | (ushort)DAT_00ce06) & 0x55) << 8
               | ((DAT_00ce08 & 2) << 5 | (DAT_00ce08 & 2) << 3 | (DAT_00ce08 & 1) << 2 |
                 DAT_00ce08 & 1) << 1 | (((ushort)DAT_00ce05 << 4 | (ushort)DAT_00ce04) & 0x55) << 9
  ;
  DAT_00f980 = (((ushort)DAT_00ce07 << 4 | (ushort)DAT_00ce06) & 0xaa) << 7 |
               (((ushort)DAT_00ce05 << 4 | (ushort)DAT_00ce04) & 0xaa) << 8;
  DAT_00ce09 = USHORT_093716._1_1_ & 0xf;
  DAT_00ce0a = (byte)USHORT_093718 & 0xf;
  DAT_00ce0b = USHORT_093718._1_1_ & 0xf;
  DAT_00f982 = (DAT_00ce0b & 8) << 3 | (DAT_00ce0b & 8) << 1 | DAT_00ce0b & 4 |
               (DAT_00ce0b & 4) >> 2 |
               ((DAT_00ce0a & 8) << 3 | (DAT_00ce0a & 4) << 2 | (DAT_00ce0a & 2) << 1 |
               DAT_00ce0a & 1) << 8 |
               ((DAT_00ce0b & 2) << 5 | (DAT_00ce0b & 2) << 3 | (DAT_00ce0b & 1) << 2 |
               DAT_00ce0b & 1) << 1 |
               ((DAT_00ce09 & 8) << 3 | (DAT_00ce09 & 4) << 2 | (DAT_00ce09 & 2) << 1 |
               DAT_00ce09 & 1) << 9;
  DAT_00cdff = 0x40;
  DAT_00ce03 = 1;
  DAT_00cdfc = 0;
  v_sys_flags = v_sys_flags | 4;
  io_odrvB_frame();
  do {
  } while ((v_sys_flags & 4) != 0);
  if (((v_spi_req & 0x10) == 0) && ((v_sys_flags & 4) == 0)) {
    DAT_00f962 = CONCAT11(DAT_00cdac,DAT_00cdad);
    uVar1 = io_odrvB_cfg_check1(DAT_00cdaf,DAT_00cdb1,DAT_00cdb2);
    DAT_00f964 = DAT_00f964 | uVar1;
    uVar1 = io_odrvB_cfg_check2(DAT_00cdb4,DAT_00cdb5);
    DAT_00f966 = DAT_00f966 | uVar1;
    return;
  }
  DAT_00cdfd = 1;
  v_spi_req = v_spi_req & 0xffef;
  v_sys_flags = v_sys_flags & 0xfffb;
  return;
}


/* ---- disassembly ----
094ff2  mov 0xfdf2,0xff1e
094ff6  mov 0xf97a,0xff1e
094ffa  mov 0xf97c,0xff1e
094ffe  mov 0xf96c,0xff1c
095002  mov 0xf96e,0xff1c
095006  mov 0xf968,0xff1c
09500a  mov 0xf96a,0xff1c
09500e  mov 0xf970,0xff1c
095012  mov 0xf972,0xff1c
095016  mov 0xf964,0xff1c
09501a  mov 0xf966,0xff1c
09501e  movb RL1,0xb712
095022  andb RL1,#0xf
095026  movb 0xce04,RL1
09502a  movb RL1,0xb713
09502e  andb RL1,#0xf
095032  movb 0xce05,RL1
095036  movb RL1,0xb714
09503a  andb RL1,#0xf
09503e  movb 0xce06,RL1
095042  movb RL1,0xb715
095046  andb RL1,#0xf
09504a  movb 0xce07,RL1
09504e  movb RL1,0xb716
095052  andb RL1,#0xf
095056  movb 0xce08,RL1
09505a  movb RL1,0xce08
09505e  and r1,#0x8
095062  shl r1,#0x3
095064  movb RL2,0xce08
095068  and r2,#0x8
09506c  shl r2,#0x1
09506e  or r1,r2
095070  movb RL2,0xce08
095074  and r2,#0x4
095076  or r1,r2
095078  movb RL2,0xce08
09507c  and r2,#0x4
09507e  shr r2,#0x2
095080  or r1,r2
095082  movbz r12,0xce07
095086  shl r12,#0x4
095088  movbz r13,0xce06
09508c  or r12,r13
09508e  shl r12,#0x8
095090  or r1,r12
095092  and r1,#0x5555
095096  movb RL2,0xce08
09509a  and r2,#0x2
09509c  shl r2,#0x5
09509e  movb RL3,0xce08
0950a2  and r3,#0x2
0950a4  shl r3,#0x3
0950a6  or r2,r3
0950a8  movb RL3,0xce08
0950ac  and r3,#0x1
0950ae  shl r3,#0x2
0950b0  or r2,r3
0950b2  movb RL3,0xce08
0950b6  and r3,#0x1
0950b8  or r2,r3
0950ba  shl r2,#0x1
0950bc  movbz r12,0xce05
0950c0  shl r12,#0x4
0950c2  movbz r13,0xce04
0950c6  or r12,r13
0950c8  shl r12,#0x9
0950ca  or r2,r12
0950cc  and r2,#0xaaaa
0950d0  or r1,r2
0950d2  mov 0xf97e,r1
0950d6  movbz r12,0xce07
0950da  shl r12,#0x4
0950dc  movbz r13,0xce06
0950e0  or r12,r13
0950e2  shl r12,#0x7
0950e4  and r12,#0x5555
0950e8  movbz r13,0xce05
0950ec  shl r13,#0x4
0950ee  movbz r14,0xce04
0950f2  or r13,r14
0950f4  shl r13,#0x8
0950f6  and r13,#0xaaaa
0950fa  or r12,r13
0950fc  mov 0xf980,r12
095100  movb RL1,0xb717
095104  andb RL1,#0xf
095108  movb 0xce09,RL1
09510c  movb RL1,0xb718
095110  andb RL1,#0xf
095114  movb 0xce0a,RL1
095118  movb RL1,0xb719
09511c  andb RL1,#0xf
095120  movb 0xce0b,RL1
095124  movb RL1,0xce0b
095128  and r1,#0x8
09512c  shl r1,#0x3
09512e  movb RL2,0xce0b
095132  and r2,#0x8
095136  shl r2,#0x1
095138  or r1,r2
09513a  movb RL2,0xce0b
09513e  and r2,#0x4
095140  or r1,r2
095142  movb RL2,0xce0b
095146  and r2,#0x4
095148  shr r2,#0x2
09514a  or r1,r2
09514c  movb RL2,0xce0a
095150  and r2,#0x8
095154  shl r2,#0x3
095156  movb RL3,0xce0a
09515a  and r3,#0x4
09515c  shl r3,#0x2
09515e  or r2,r3
095160  movb RL3,0xce0a
095164  and r3,#0x2
095166  shl r3,#0x1
095168  or r2,r3
09516a  movb RL3,0xce0a
09516e  and r3,#0x1
095170  or r2,r3
095172  shl r2,#0x8
095174  or r1,r2
095176  and r1,#0x5555
09517a  movb RL2,0xce0b
09517e  and r2,#0x2
095180  shl r2,#0x5
095182  movb RL3,0xce0b
095186  and r3,#0x2
095188  shl r3,#0x3
09518a  or r2,r3
09518c  movb RL3,0xce0b
095190  and r3,#0x1
095192  shl r3,#0x2
095194  or r2,r3
095196  movb RL3,0xce0b
09519a  and r3,#0x1
09519c  or r2,r3
09519e  shl r2,#0x1
0951a0  movb RL3,0xce09
0951a4  and r3,#0x8
0951a8  shl r3,#0x3
0951aa  movb RL4,0xce09
0951ae  and r4,#0x4
0951b0  shl r4,#0x2
0951b2  or r3,r4
0951b4  movb RL4,0xce09
0951b8  and r4,#0x2
0951ba  shl r4,#0x1
0951bc  or r3,r4
0951be  movb RL4,0xce09
0951c2  and r4,#0x1
0951c4  or r3,r4
0951c6  shl r3,#0x9
0951c8  or r2,r3
0951ca  and r2,#0xaaaa
0951ce  or r1,r2
0951d0  mov 0xf982,r1
0951d4  movb RL1,#0x40
0951d8  movb 0xcdff,RL1
0951dc  movb RL2,#0x1
0951de  movb 0xce03,RL2
0951e2  movb 0xcdfc,0xff1c
0951e6  bset 0xfd96.0x2
0951e8  calls 0x09525a
0951ec  mov r12,0xfe52
0951f0  jnb 0xfd96.0x2,0x095210
0951f4  mov r13,0xfe52
0951f8  sub r13,r12
0951fa  cmp r13,#0xbb
0951fe  jmpr cc_NC,0x095210
095200  LAB_095200: jnb 0xfd96.0x2,0x095210
095204  mov r13,0xfe52
095208  sub r13,r12
09520a  cmp r13,#0xbb
09520e  jmpr cc_C,0x095200
095210  LAB_095210: jb 0xfdea.0x4,0x095218
095214  jnb 0xfd96.0x2,0x095224
095218  LAB_095218: movb RL1,#0x1
09521a  movb 0xcdfd,RL1
09521e  bclr 0xfdea.0x4
095220  bclr 0xfd96.0x2
095222  rets
095224  LAB_095224: movbz r12,0xcdac
095228  shl r12,#0x8
09522a  movbz r13,0xcdad
09522e  or r12,r13
095230  mov 0xf962,r12
095234  movbz r12,0xcdaf
095238  movbz r13,0xcdb1
09523c  movbz r14,0xcdb2
095240  calls 0x095a84
095244  or 0xf964,r4
095248  movbz r12,0xcdb4
09524c  movbz r13,0xcdb5
095250  calls 0x095b18
095254  or 0xf966,r4
095258  rets
*/
