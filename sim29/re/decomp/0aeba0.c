// obd_dtc_buf_append @ 0aeba0  (126 bytes)

/* Appends 16-bit DTC code (plus optional status/env byte) to diagnostic response buffer
   0xCAFA/0xE124 with length limit 0xE140/0xE141 (called by 0aec1e) */

undefined2 obd_dtc_buf_append(undefined2 unaff_00000000)

{
  short sVar1;
  byte bVar2;
  char cVar3;
  undefined1 uVar4;
  ushort uVar5;
  ushort uVar6;
  bool bVar7;
  
  uVar6 = DAT_00cafc;
  bVar7 = false;
  while( true ) {
    sVar1 = DAT_00cafa;
    uVar5 = sVar1 - 2;
    if ((uVar5 < uVar6) || (bVar7)) break;
    uVar5 = uVar6 + 1;
    if (unaff_00000000._1_1_ == *(char *)((uint3)(uVar6 & 0x3fff) + 0xf0000)) {
      uVar6 = uVar6 + 2;
      if ((char)unaff_00000000 == *(char *)((uint3)(uVar5 & 0x3fff) + 0xf0000)) {
        bVar7 = true;
      }
    }
    else {
      uVar6 = uVar6 + 2;
    }
  }
  if (bVar7) {
    uVar4 = 1;
  }
  else {
    bVar2 = DAT_00e141;
    uVar5 = bVar2 + 1;
    bVar2 = DAT_00e140;
    if (uVar5 < bVar2) {
      uVar6 = DAT_00cafa;
      sVar1 = DAT_00cafa;
      DAT_00cafa = sVar1 + 1;
      *(char *)((uint3)(uVar6 & 0x3fff) + 0xf0000) = unaff_00000000._1_1_;
      uVar6 = DAT_00cafa;
      sVar1 = DAT_00cafa;
      DAT_00cafa = sVar1 + 1;
      *(char *)((uint3)(uVar6 & 0x3fff) + 0xf0000) = (char)unaff_00000000;
      uVar5 = CONCAT11((char)(uVar5 >> 8),2);
      cVar3 = DAT_00e141;
      DAT_00e141 = cVar3 + '\x02';
      uVar4 = 1;
    }
    else {
      uVar4 = 2;
    }
  }
  return CONCAT11((char)(uVar5 >> 8),uVar4);
}


/* ---- disassembly ----
0aeba0  mov [-r0],r9
0aeba2  mov [-r0],r8
0aeba4  mov [-r0],r6
0aeba6  mov r8,0xcafc
0aebaa  bclr r9.0x0
0aebac  jmpr cc_UC,0x0aebc8
0aebae  LAB_0aebae: movb RL4,[r0+#0x7]
0aebb2  movb RL5,[r8+]
0aebb4  cmpb RL4,RL5
0aebb6  jmpr cc_NE,0x0aebc6
0aebb8  movb RL5,[r0+#0x6]
0aebbc  movb RL3,[r8+]
0aebbe  cmpb RL5,RL3
0aebc0  jmpr cc_NE,0x0aebc8
0aebc2  bset r9.0x0
0aebc4  jmpr cc_UC,0x0aebc8
0aebc6  LAB_0aebc6: add r8,#0x1
0aebc8  LAB_0aebc8: mov r4,0xcafa
0aebcc  sub r4,#0x2
0aebce  cmp r8,r4
0aebd0  jmpr cc_UGT,0x0aebd6
0aebd2  jnb r9.0x0,0x0aebae
0aebd6  LAB_0aebd6: jb r9.0x0,0x0aec12
0aebda  movbz r4,0xe141
0aebde  add r4,#0x1
0aebe0  movbz r5,0xe140
0aebe4  cmp r4,r5
0aebe6  jmpr cc_SGE,0x0aec0e
0aebe8  movb RL4,[r0+#0x7]
0aebec  mov r5,0xcafa
0aebf0  sub 0xcafa,0xff1e
0aebf4  movb [r5],RL4
0aebf6  movb RL4,[r0+#0x6]
0aebfa  mov r5,0xcafa
0aebfe  sub 0xcafa,0xff1e
0aec02  movb [r5],RL4
0aec04  movb RL4,#0x2
0aec06  addb 0xe141,RL4
0aec0a  movb RL6,#0x1
0aec0c  jmpr cc_UC,0x0aec14
0aec0e  LAB_0aec0e: movb RL6,#0x2
0aec10  jmpr cc_UC,0x0aec14
0aec12  LAB_0aec12: movb RL6,#0x1
0aec14  LAB_0aec14: movb RL4,RL6
0aec16  mov r6,[r0+]
0aec18  mov r8,[r0+]
0aec1a  mov r9,[r0+]
0aec1c  rets
*/
