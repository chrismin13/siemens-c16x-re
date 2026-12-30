// diag_io_seq_test_svc @ 0ad4be  (278 bytes)

/* KWP Service $31 KOEO sequential actuator self-test handler (called by 0a26ce/0a2790/0a2866):
   single-channel or all (0xFF) test when engine stopped & KL15 on */

undefined1 diag_io_seq_test_svc(char param_1,ushort param_2)

{
  ushort uVar1;
  char cVar2;
  undefined1 uVar3;
  byte bVar4;
  
  uVar3 = 0;
  cVar2 = DAT_00ca7c;
  if (cVar2 == '\0') {
    if (param_1 == '\0') {
      uVar1 = v_eng_state_flags;
      if ((((uVar1 & 0x100) == 0) || (uVar1 = DAT_00fdaa, (uVar1 & 0x4000) == 0)) ||
         (bVar4 = v_vss_kmh, DAT_0f21d9 <= bVar4)) {
        uVar3 = 0;
      }
      else if (param_2 == 0xff) {
        uVar1 = v_eng_wot_io_flags;
        v_eng_wot_io_flags = uVar1 | 0x2000;
        uVar3 = 3;
        DAT_00ca7c = 2;
        uVar1 = v_mon_reaction_flags;
        v_mon_reaction_flags = uVar1 | 1;
      }
      else if (param_2 < DAT_00f3e9) {
        uVar1 = *(ushort *)((uint3)(param_2 * 0x18) + 0x9203c);
        *(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000) =
             *(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000) & 0xffbf | 0x40;
        uVar3 = 3;
        DAT_00ca7c = 2;
        uVar1 = v_mon_reaction_flags;
        v_mon_reaction_flags = uVar1 | 1;
      }
      else {
        uVar3 = 0;
      }
    }
    else if (param_1 == '\x02') {
      uVar3 = 2;
    }
    else {
      uVar3 = 0;
    }
  }
  else if (cVar2 == '\x02') {
    if (param_1 == '\x03') {
      uVar1 = v_eng_wot_io_flags;
      v_eng_wot_io_flags = uVar1 | 0x4000;
      uVar3 = 3;
    }
    else if (param_1 == '\x01') {
      uVar1 = v_eng_wot_io_flags;
      v_eng_wot_io_flags = uVar1 | 0x8000;
      uVar3 = 3;
    }
    else if (param_1 == '\x02') {
      uVar1 = DAT_00fdaa;
      if ((((uVar1 & 0x4000) == 0) || (uVar1 = v_eng_state_flags, (uVar1 & 0x100) == 0)) ||
         (bVar4 = v_vss_kmh, DAT_0f21d9 <= bVar4)) {
        uVar1 = v_eng_wot_io_flags;
        v_eng_wot_io_flags = uVar1 | 0x8000;
        uVar3 = 3;
      }
      else {
        uVar1 = v_mon_reaction_flags;
        if ((uVar1 & 0x40) == 0) {
          uVar3 = 3;
        }
        else if ((param_2 == 0xff) || (param_2 < DAT_00f3e9)) {
          if (param_2 != 0xff) {
            for (bVar4 = 0; bVar4 < DAT_00f3e9; bVar4 = bVar4 + 1) {
              uVar1 = *(ushort *)((uint3)((ushort)bVar4 * 0x18) + 0x9203c);
              *(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000) =
                   *(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000) & 0xffbf;
            }
          }
          uVar1 = v_eng_wot_io_flags;
          v_eng_wot_io_flags = uVar1 & 0xbfff;
          uVar1 = v_eng_wot_io_flags;
          v_eng_wot_io_flags = uVar1 & 0x7fff;
          uVar1 = v_eng_wot_io_flags;
          v_eng_wot_io_flags = uVar1 & 0xdfff;
          DAT_00ca7c = 0;
          uVar3 = 2;
        }
        else {
          uVar3 = 0;
        }
      }
    }
    else {
      uVar3 = 1;
    }
  }
  else {
    DAT_00ca7c = 0;
  }
  return uVar3;
}


/* ---- disassembly ----
0ad4be  mov [-r0],r7
0ad4c0  mov [-r0],r6
0ad4c2  movb RL6,#0x0
0ad4c4  movb RL4,0xca7c
0ad4c8  cmpb RL4,#0x0
0ad4ca  jmpr cc_EQ,0x0ad4d4
0ad4cc  cmpb RL4,#0x2
0ad4ce  jmpr cc_EQ,0x0ad540
0ad4d0  jmpa cc_UC,0x0ad5c8
0ad4d4  LAB_0ad4d4: mov r4,r12
0ad4d6  cmpb RL4,#0x0
0ad4d8  jmpr cc_EQ,0x0ad4e0
0ad4da  cmpb RL4,#0x2
0ad4dc  jmpr cc_EQ,0x0ad538
0ad4de  jmpr cc_UC,0x0ad53c
0ad4e0  LAB_0ad4e0: jnb 0xfd30.0x8,0x0ad534
0ad4e4  jnb 0xfdaa.0xe,0x0ad534
0ad4e8  movb RL4,0xe39e
0ad4ec  cmpb RL4,0x21d9
0ad4f0  jmpr cc_NC,0x0ad534
0ad4f2  cmp r13,#0xff
0ad4f6  jmpr cc_NE,0x0ad508
0ad4f8  bset 0xfd32.0xd
0ad4fa  movb RL6,#0x3
0ad4fc  movb RL5,#0x2
0ad4fe  movb 0xca7c,RL5
0ad502  bset 0xfd34.0x0
0ad504  jmpa cc_UC,0x0ad5cc
0ad508  LAB_0ad508: movbz r4,0xf3e9
0ad50c  cmp r13,r4
0ad50e  jmpr cc_NC,0x0ad530
0ad510  mov r4,r13
0ad512  shl r4,#0x2
0ad514  sub r4,r13
0ad516  shl r4,#0x3
0ad518  mov r5,[r4+#0x603c]
0ad51c  mov r4,[r5]
0ad51e  bfldl r4,#0x40,#0x40
0ad522  mov [r5],r4
0ad524  movb RL6,#0x3
0ad526  movb RL4,#0x2
0ad528  movb 0xca7c,RL4
0ad52c  bset 0xfd34.0x0
0ad52e  jmpr cc_UC,0x0ad5cc
0ad530  LAB_0ad530: movb RL6,#0x0
0ad532  jmpr cc_UC,0x0ad5cc
0ad534  LAB_0ad534: movb RL6,#0x0
0ad536  jmpr cc_UC,0x0ad5cc
0ad538  LAB_0ad538: movb RL6,#0x2
0ad53a  jmpr cc_UC,0x0ad5cc
0ad53c  LAB_0ad53c: movb RL6,#0x0
0ad53e  jmpr cc_UC,0x0ad5cc
0ad540  LAB_0ad540: mov r4,r12
0ad542  cmpb RL4,#0x3
0ad544  jmpr cc_EQ,0x0ad550
0ad546  cmpb RL4,#0x1
0ad548  jmpr cc_EQ,0x0ad556
0ad54a  cmpb RL4,#0x2
0ad54c  jmpr cc_EQ,0x0ad55c
0ad54e  jmpr cc_UC,0x0ad5c4
0ad550  LAB_0ad550: bset 0xfd32.0xe
0ad552  movb RL6,#0x3
0ad554  jmpr cc_UC,0x0ad5cc
0ad556  LAB_0ad556: bset 0xfd32.0xf
0ad558  movb RL6,#0x3
0ad55a  jmpr cc_UC,0x0ad5cc
0ad55c  LAB_0ad55c: jnb 0xfdaa.0xe,0x0ad5be
0ad560  jnb 0xfd30.0x8,0x0ad5be
0ad564  movb RL4,0xe39e
0ad568  cmpb RL4,0x21d9
0ad56c  jmpr cc_NC,0x0ad5be
0ad56e  jnb 0xfd34.0x6,0x0ad5ba
0ad572  cmp r13,#0xff
0ad576  jmpr cc_EQ,0x0ad580
0ad578  movbz r4,0xf3e9
0ad57c  cmp r13,r4
0ad57e  jmpr cc_NC,0x0ad5b6
0ad580  LAB_0ad580: cmp r13,#0xff
0ad584  jmpr cc_EQ,0x0ad5a8
0ad586  movb RL7,#0x0
0ad588  jmpr cc_UC,0x0ad5a2
0ad58a  LAB_0ad58a: movbz r4,RL7
0ad58c  mov r5,r4
0ad58e  shl r5,#0x2
0ad590  sub r5,r4
0ad592  shl r5,#0x3
0ad594  mov r4,[r5+#0x603c]
0ad598  mov r5,[r4]
0ad59a  and r5,#0xffbf
0ad59e  mov [r4],r5
0ad5a0  addb RL7,#0x1
0ad5a2  LAB_0ad5a2: cmpb RL7,0xf3e9
0ad5a6  jmpr cc_C,0x0ad58a
0ad5a8  LAB_0ad5a8: bclr 0xfd32.0xe
0ad5aa  bclr 0xfd32.0xf
0ad5ac  bclr 0xfd32.0xd
0ad5ae  movb 0xca7c,0xff1c
0ad5b2  movb RL6,#0x2
0ad5b4  jmpr cc_UC,0x0ad5cc
0ad5b6  LAB_0ad5b6: movb RL6,#0x0
0ad5b8  jmpr cc_UC,0x0ad5cc
0ad5ba  LAB_0ad5ba: movb RL6,#0x3
0ad5bc  jmpr cc_UC,0x0ad5cc
0ad5be  LAB_0ad5be: bset 0xfd32.0xf
0ad5c0  movb RL6,#0x3
0ad5c2  jmpr cc_UC,0x0ad5cc
0ad5c4  LAB_0ad5c4: movb RL6,#0x1
0ad5c6  jmpr cc_UC,0x0ad5cc
0ad5c8  LAB_0ad5c8: movb 0xca7c,0xff1c
0ad5cc  LAB_0ad5cc: movb RL4,RL6
0ad5ce  mov r6,[r0+]
0ad5d0  mov r7,[r0+]
0ad5d2  rets
*/
