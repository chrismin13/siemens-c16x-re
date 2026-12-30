// io_main_rly_boot_init @ 0a0936  (142 bytes)

/* Boot init (0dd90c) for main-relay diagnostics: refreshes 0xFD20.0/.2/.3/.4 & 0xE069 from DTCs
   0x69/0x22/0x21, arms 10 ms timer 21 (0xF7FC=13 -> 130 ms) & queues task 0x3C (0a0af2) */

void io_main_rly_boot_init(void)

{
  ushort uVar1;
  ushort uVar2;
  
  uVar1 = PSW;
  uVar2 = PSW;
  PSW = uVar2 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
  uVar2 = PSW;
  uVar1 = DAT_00fd20;
  DAT_00fd20 = uVar1 & 0xfffe | (uVar2 & 0x40) >> 6;
  v_main_rly_odrv_st =
       (byte)*(undefined2 *)((uint3)((ushort)PTR_DAT_092736 & 0x3fff) + 0xf0000) & 0xf;
  uVar1 = PSW;
  uVar2 = PSW;
  PSW = uVar2 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
  uVar2 = PSW;
  uVar1 = DAT_00fd20;
  DAT_00fd20 = uVar1 & 0xffef | ((uVar2 & 0x40) >> 6) << 4;
  uVar1 = PSW;
  uVar2 = PSW;
  PSW = uVar2 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
  uVar2 = PSW;
  uVar1 = DAT_00fd20;
  DAT_00fd20 = uVar1 & 0xfffb | ((uVar2 & 0x40) >> 6) << 2;
  uVar1 = PSW;
  uVar2 = PSW;
  PSW = uVar2 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
  uVar2 = PSW;
  uVar1 = DAT_00fd20;
  DAT_00fd20 = uVar1 & 0xfff7 | ((uVar2 & 0x40) >> 6) << 3;
  DAT_00f7fc = 0xd;
  *(undefined1 *)((uint3)DAT_00f433 + 0xf456) = 0x3c;
  DAT_00f433 = DAT_00f433 + 1 & 0x7f;
  if (DAT_00f433 == v_sched_q2_head) {
    uVar1 = DAT_00fd96;
    DAT_00fd96 = uVar1 | 0x80;
    v_sched_q2_head = v_sched_q2_head + 1 & 0x7f;
  }
  return;
}


/* ---- disassembly ----
0a0936  mov r4,0x6736
0a093a  mov r5,[r4]
0a093c  shr r5,#0x8
0a093e  and r5,#0x1
0a0940  cmp r5,#0x0
0a0942  bmovn 0xff10.0x6,0xff10.0x3
0a0946  bmov 0xfd20.0x0,0xff10.0x6
0a094a  mov r5,[r4]
0a094c  and r5,#0xf
0a0950  movb 0xe069,RL5
0a0954  mov r5,0x6470
0a0958  mov r2,[r5]
0a095a  shr r2,#0x8
0a095c  and r2,#0x1
0a095e  cmp r2,#0x0
0a0960  bmovn 0xff10.0x6,0xff10.0x3
0a0964  bmov 0xfd20.0x4,0xff10.0x6
0a0968  mov r2,[r5]
0a096a  shr r2,#0x5
0a096c  and r2,#0x1
0a096e  cmp r2,#0x0
0a0970  bmovn 0xff10.0x6,0xff10.0x3
0a0974  bmov 0xfd20.0x2,0xff10.0x6
0a0978  mov r2,0x6466
0a097c  mov r3,[r2]
0a097e  shr r3,#0x8
0a0980  and r3,#0x1
0a0982  cmp r3,#0x0
0a0984  bmovn 0xff10.0x6,0xff10.0x3
0a0988  bmov 0xfd20.0x3,0xff10.0x6
0a098c  mov r3,#0xd
0a098e  mov 0xf7fc,r3
0a0992  movb RL4,#0x3c
0a0996  movbz r1,0xf433
0a099a  movb [r1+#0xf456],RL4
0a099e  movb RL4,0xf433
0a09a2  addb RL4,#0x1
0a09a4  andb RL4,#0x7f
0a09a8  movb 0xf433,RL4
0a09ac  cmpb RL4,0xf432
0a09b0  jmpr cc_NE,0x0a09c2
0a09b2  bset 0xfd96.0x7
0a09b4  movb RL5,0xf432
0a09b8  addb RL5,#0x1
0a09ba  andb RL5,#0x7f
0a09be  movb 0xf432,RL5
0a09c2  LAB_0a09c2: rets
*/
