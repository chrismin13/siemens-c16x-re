// io_trap63_drv_retry_tmr @ 0eef70  (290 bytes)

/* vec 0x63 TRAP 0x63 (bank 0xFC4E): 4-ch output-driver fault retry holdoff timers (0xF840..0xF846,
   reload 0x97=151) masking 0xF85E -> 0xF860 */

void io_trap63_drv_retry_tmr(void)

{
  short sVar1;
  ushort uVar2;
  
  uVar2 = DAT_00f85e;
  if ((uVar2 & 0x400) == 0) {
    sVar1 = DAT_00f846;
    if (sVar1 == 0) {
      uVar2 = DAT_00f860;
      DAT_00f860 = uVar2 & 0xfbff;
    }
    else {
      DAT_00f846 = sVar1 + -1;
      uVar2 = DAT_00f860;
      DAT_00f860 = uVar2 | 0x400;
    }
  }
  else {
    DAT_00f846 = 0x97;
    uVar2 = DAT_00f860;
    DAT_00f860 = uVar2 & 0xfbff;
  }
  uVar2 = DAT_00f85e;
  if ((uVar2 & 0x4000) == 0) {
    sVar1 = DAT_00f844;
    if (sVar1 == 0) {
      uVar2 = DAT_00f860;
      DAT_00f860 = uVar2 & 0xbfff;
    }
    else {
      DAT_00f844 = sVar1 + -1;
      uVar2 = DAT_00f860;
      DAT_00f860 = uVar2 | 0x4000;
    }
  }
  else {
    DAT_00f844 = 0x97;
    uVar2 = DAT_00f860;
    DAT_00f860 = uVar2 & 0xbfff;
  }
  uVar2 = DAT_00f85e;
  if ((uVar2 & 0x1000) == 0) {
    sVar1 = DAT_00f842;
    if (sVar1 == 0) {
      uVar2 = DAT_00f860;
      DAT_00f860 = uVar2 & 0xefff;
    }
    else {
      DAT_00f842 = sVar1 + -1;
      uVar2 = DAT_00f860;
      DAT_00f860 = uVar2 | 0x1000;
    }
  }
  else {
    DAT_00f842 = 0x97;
    uVar2 = DAT_00f860;
    DAT_00f860 = uVar2 & 0xefff;
  }
  uVar2 = DAT_00f85e;
  if ((uVar2 & 0x100) == 0) {
    sVar1 = DAT_00f840;
    if (sVar1 == 0) {
      uVar2 = DAT_00f860;
      DAT_00f860 = uVar2 & 0xfeff;
    }
    else {
      DAT_00f840 = sVar1 + -1;
      uVar2 = DAT_00f860;
      DAT_00f860 = uVar2 | 0x100;
    }
  }
  else {
    DAT_00f840 = 0x97;
    uVar2 = DAT_00f860;
    DAT_00f860 = uVar2 & 0xfeff;
  }
  return;
}


/* ---- disassembly ----
0eef70  scxt 0xfe10,#0xfc4e
0eef74  nop
0eef76  mov r5,0xf85e
0eef7a  and r5,#0x400
0eef7e  jmpr cc_NE,0x0eefa8
0eef80  mov r5,0xf846
0eef84  jmpr cc_EQ,0x0eef9a
0eef86  sub r5,#0x1
0eef88  mov 0xf846,r5
0eef8c  mov r5,0xf860
0eef90  or r5,#0x400
0eef94  mov 0xf860,r5
0eef98  jmpr cc_UC,0x0eefa6
0eef9a  LAB_0eef9a: mov r5,0xf860
0eef9e  and r5,#0xfbff
0eefa2  mov 0xf860,r5
0eefa6  LAB_0eefa6: jmpr cc_UC,0x0eefbc
0eefa8  LAB_0eefa8: mov r5,#0x97
0eefac  mov 0xf846,r5
0eefb0  mov r5,0xf860
0eefb4  and r5,#0xfbff
0eefb8  mov 0xf860,r5
0eefbc  LAB_0eefbc: mov r5,0xf85e
0eefc0  and r5,#0x4000
0eefc4  jmpr cc_NE,0x0eefee
0eefc6  mov r5,0xf844
0eefca  jmpr cc_EQ,0x0eefe0
0eefcc  sub r5,#0x1
0eefce  mov 0xf844,r5
0eefd2  mov r5,0xf860
0eefd6  or r5,#0x4000
0eefda  mov 0xf860,r5
0eefde  jmpr cc_UC,0x0eefec
0eefe0  LAB_0eefe0: mov r5,0xf860
0eefe4  and r5,#0xbfff
0eefe8  mov 0xf860,r5
0eefec  LAB_0eefec: jmpr cc_UC,0x0ef002
0eefee  LAB_0eefee: mov r5,#0x97
0eeff2  mov 0xf844,r5
0eeff6  mov r5,0xf860
0eeffa  and r5,#0xbfff
0eeffe  mov 0xf860,r5
0ef002  LAB_0ef002: mov r5,0xf85e
0ef006  and r5,#0x1000
0ef00a  jmpr cc_NE,0x0ef034
0ef00c  mov r5,0xf842
0ef010  jmpr cc_EQ,0x0ef026
0ef012  sub r5,#0x1
0ef014  mov 0xf842,r5
0ef018  mov r5,0xf860
0ef01c  or r5,#0x1000
0ef020  mov 0xf860,r5
0ef024  jmpr cc_UC,0x0ef032
0ef026  LAB_0ef026: mov r5,0xf860
0ef02a  and r5,#0xefff
0ef02e  mov 0xf860,r5
0ef032  LAB_0ef032: jmpr cc_UC,0x0ef048
0ef034  LAB_0ef034: mov r5,#0x97
0ef038  mov 0xf842,r5
0ef03c  mov r5,0xf860
0ef040  and r5,#0xefff
0ef044  mov 0xf860,r5
0ef048  LAB_0ef048: mov r5,0xf85e
0ef04c  and r5,#0x100
0ef050  jmpr cc_NE,0x0ef07a
0ef052  mov r5,0xf840
0ef056  jmpr cc_EQ,0x0ef06c
0ef058  sub r5,#0x1
0ef05a  mov 0xf840,r5
0ef05e  mov r5,0xf860
0ef062  or r5,#0x100
0ef066  mov 0xf860,r5
0ef06a  jmpr cc_UC,0x0ef078
0ef06c  LAB_0ef06c: mov r5,0xf860
0ef070  and r5,#0xfeff
0ef074  mov 0xf860,r5
0ef078  LAB_0ef078: jmpr cc_UC,0x0ef08e
0ef07a  LAB_0ef07a: mov r5,#0x97
0ef07e  mov 0xf840,r5
0ef082  mov r5,0xf860
0ef086  and r5,#0xfeff
0ef08a  mov 0xf860,r5
0ef08e  LAB_0ef08e: pop 0xfe10
0ef090  reti
*/
