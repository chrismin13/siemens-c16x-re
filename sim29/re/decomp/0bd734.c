// obd_freeze_frame_read @ 0bd734  (80 bytes)

/* Reads OBD-II Mode $02 freeze-frame buffer (28B into 0xCDB4) via 0af610 when refresh latch 0xE1B0
   is set */

undefined2 obd_freeze_frame_read(undefined1 param_1)

{
  char cVar1;
  undefined1 uVar2;
  undefined1 extraout_RL4;
  undefined2 in_r4;
  undefined1 uVar3;
  undefined1 extraout_RH4;
  undefined1 auStack_4 [4];
  
  cVar1 = DAT_00e1b0;
  uVar3 = (undefined1)((ushort)in_r4 >> 8);
  if (cVar1 == '\0') {
    uVar2 = DAT_00e1b2;
    DAT_00e1b1 = uVar2;
  }
  else {
    obd_ff_read_svc(2,1,param_1,0,0x1c,auStack_4,0xcdb4);
    DAT_00e1b2 = extraout_RL4;
    DAT_00e1b1 = extraout_RL4;
    DAT_00e1b0 = 0;
    uVar3 = extraout_RH4;
  }
  uVar2 = DAT_00e1b1;
  return CONCAT11(uVar3,uVar2);
}


/* ---- disassembly ----
0bd734  mov [-r0],r12
0bd736  sub r0,#0x2
0bd738  movb RL4,0xe1b0
0bd73c  cmpb RL4,#0x0
0bd73e  jmpr cc_EQ,0x0bd772
0bd740  mov r4,#0xcdb4
0bd744  mov [-r0],r4
0bd746  mov r5,#0x2
0bd748  add r5,r0
0bd74a  mov [-r0],r5
0bd74c  mov r5,#0x1c
0bd750  mov [-r0],r5
0bd752  mov r12,#0x2
0bd754  mov r13,#0x1
0bd756  movb RL4,[r0+#0x8]
0bd75a  movbz r14,RL4
0bd75c  mov r15,#0x0
0bd75e  calls 0x0af610
0bd762  add r0,#0x6
0bd764  movb 0xe1b2,RL4
0bd768  movb 0xe1b1,RL4
0bd76c  movb 0xe1b0,0xff1c
0bd770  jmpr cc_UC,0x0bd77a
0bd772  LAB_0bd772: movb RL4,0xe1b2
0bd776  movb 0xe1b1,RL4
0bd77a  LAB_0bd77a: movb RL4,0xe1b1
0bd77e  add r0,#0x2
0bd780  add r0,#0x2
0bd782  rets
*/
