// obd_misf_emiss1_mon_done @ 0c9302  (32 bytes)

/* called by 0c6b3a after first 1000-rev window: sets test-ran bit 0x20 on 4 first-window emission
   records 0xE212[0..3]+4 */

void obd_misf_emiss1_mon_done(void)

{
  ushort uVar1;
  byte bVar2;
  
  bVar2 = 0;
  do {
    uVar1 = (ushort)bVar2 * 6 + 0xe216;
    *(byte *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
         *(byte *)((uint3)(uVar1 & 0x3fff) + 0x70000) | 0x20;
    bVar2 = bVar2 + 1;
  } while (bVar2 < 4);
  return;
}


/* ---- disassembly ----
0c9302  movb RL1,#0x0
0c9304  LAB_0c9304: mov r12,#0xe216
0c9308  movbz r13,RL1
0c930a  mov r14,r13
0c930c  shl r14,#0x2
0c930e  sub r14,r13
0c9310  shl r14,#0x1
0c9312  add r12,r14
0c9314  movb RL2,[r12]
0c9316  bset r2.0x5
0c9318  movb [r12],RL2
0c931a  addb RL1,#0x1
0c931c  cmpb RL1,#0x4
0c931e  jmpr cc_C,0x0c9304
0c9320  rets
*/
