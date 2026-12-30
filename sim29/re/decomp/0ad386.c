// diag_io_ctrl_svc @ 0ad386  (308 bytes)

/* KWP Service $30 InputOutputControl handler (called by 0a24b4/0a2ce0): start/stop/abort actuator
   overrides in 24 B table 0x92030 (count 0xF3E9) */

undefined2 diag_io_ctrl_svc(char param_1,ushort param_2,undefined2 param_3)

{
  ushort uVar1;
  ushort uVar2;
  undefined1 uVar3;
  bool bVar4;
  ushort uVar5;
  
  DAT_00ca7a = param_3;
  uVar2 = (ushort)DAT_00f3e9;
  if (param_2 < uVar2) {
    if (param_1 == '\0') {
      uVar5 = param_2 * 0x18 + 0x603c;
      uVar2 = *(ushort *)((uint3)(uVar5 & 0x3fff) + 0xf0000);
      if ((*(ushort *)((uint3)(uVar2 & 0x3fff) + 0xf0000) & 0x20) == 0) {
        uVar1 = DAT_00fdaa;
        if ((uVar1 & 0x4000) == 0) {
          uVar3 = 0;
        }
        else {
          uVar2 = *(ushort *)((uint3)(uVar5 & 0x3fff) + 0xf0000);
          *(ushort *)((uint3)(uVar2 & 0x3fff) + 0xf0000) =
               *(ushort *)((uint3)(uVar2 & 0x3fff) + 0xf0000) & 0xffdf | 0x20;
          uVar2 = *(ushort *)((uint3)(uVar5 & 0x3fff) + 0xf0000);
          *(ushort *)((uint3)(uVar2 & 0x3fff) + 0xf0000) =
               *(ushort *)((uint3)(uVar2 & 0x3fff) + 0xf0000) & 0xffef | 0x10;
          uVar3 = 3;
          uVar5 = v_eng_wot_io_flags;
          v_eng_wot_io_flags = uVar5 | 0x1000;
        }
      }
      else {
        uVar2 = *(ushort *)((uint3)(uVar5 & 0x3fff) + 0xf0000);
        *(ushort *)((uint3)(uVar2 & 0x3fff) + 0xf0000) =
             *(ushort *)((uint3)(uVar2 & 0x3fff) + 0xf0000) & 0xffef | 0x10;
        uVar3 = 3;
        uVar5 = v_eng_wot_io_flags;
        v_eng_wot_io_flags = uVar5 | 0x1000;
      }
    }
    else if (param_1 == '\x02') {
      uVar2 = DAT_00fdaa;
      if ((uVar2 & 0x4000) == 0) {
        for (uVar5 = 0; uVar2 = (ushort)DAT_00f3e9, uVar5 < uVar2; uVar5 = uVar5 + 1) {
          uVar1 = uVar5 * 0x18 + 0x603c;
          uVar2 = *(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000);
          *(ushort *)((uint3)(uVar2 & 0x3fff) + 0xf0000) =
               *(ushort *)((uint3)(uVar2 & 0x3fff) + 0xf0000) & 0xffdf;
          uVar2 = *(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000);
          *(ushort *)((uint3)(uVar2 & 0x3fff) + 0xf0000) =
               *(ushort *)((uint3)(uVar2 & 0x3fff) + 0xf0000) & 0xffef;
        }
        uVar3 = 3;
        uVar5 = v_eng_wot_io_flags;
        v_eng_wot_io_flags = uVar5 | 0x1000;
      }
      else {
        uVar5 = 0;
        bVar4 = true;
        while ((uVar2 = (ushort)DAT_00f3e9, uVar5 < uVar2 && (bVar4))) {
          if ((*(ushort *)((uint3)(*(ushort *)((uint3)(uVar5 * 0x18) + 0x9203c) & 0x3fff) + 0xf0000)
              & 0x20) != 0) {
            bVar4 = false;
          }
          uVar5 = uVar5 + 1;
        }
        if (bVar4) {
          uVar3 = 2;
        }
        else {
          uVar3 = 3;
        }
      }
    }
    else if (param_1 == '\x01') {
      uVar5 = param_2 * 0x18 + 0x603c;
      uVar2 = *(ushort *)((uint3)(uVar5 & 0x3fff) + 0xf0000);
      if ((*(ushort *)((uint3)(uVar2 & 0x3fff) + 0xf0000) & 0x20) == 0) {
        uVar3 = 0;
      }
      else {
        uVar2 = *(ushort *)((uint3)(uVar5 & 0x3fff) + 0xf0000);
        *(ushort *)((uint3)(uVar2 & 0x3fff) + 0xf0000) =
             *(ushort *)((uint3)(uVar2 & 0x3fff) + 0xf0000) & 0xffdf;
        uVar2 = *(ushort *)((uint3)(uVar5 & 0x3fff) + 0xf0000);
        *(ushort *)((uint3)(uVar2 & 0x3fff) + 0xf0000) =
             *(ushort *)((uint3)(uVar2 & 0x3fff) + 0xf0000) & 0xffef;
        uVar3 = 3;
        uVar5 = v_eng_wot_io_flags;
        v_eng_wot_io_flags = uVar5 | 0x1000;
      }
    }
    else {
      uVar2 = *(ushort *)
               ((uint3)(*(ushort *)((uint3)(param_2 * 0x18) + 0x9203c) & 0x3fff) + 0xf0000);
      if ((uVar2 & 0x20) == 0) {
        uVar3 = 0;
      }
      else {
        uVar3 = 1;
      }
    }
  }
  else {
    uVar3 = 0;
  }
  return CONCAT11((char)(uVar2 >> 8),uVar3);
}


/* ---- disassembly ----
0ad386  mov [-r0],r9
0ad388  mov [-r0],r6
0ad38a  mov 0xca7a,r14
0ad38e  movbz r4,0xf3e9
0ad392  cmp r13,r4
0ad394  jmpa cc_NC,0x0ad4b0
0ad398  mov r4,r12
0ad39a  cmpb RL4,#0x0
0ad39c  jmpr cc_EQ,0x0ad3aa
0ad39e  cmpb RL4,#0x2
0ad3a0  jmpr cc_EQ,0x0ad3f4
0ad3a2  cmpb RL4,#0x1
0ad3a4  jmpr cc_EQ,0x0ad462
0ad3a6  jmpa cc_UC,0x0ad496
0ad3aa  LAB_0ad3aa: mov r1,#0x603c
0ad3ae  mov r4,r13
0ad3b0  shl r4,#0x2
0ad3b2  sub r4,r13
0ad3b4  shl r4,#0x3
0ad3b6  add r1,r4
0ad3b8  mov r4,[r1]
0ad3ba  mov r5,[r4]
0ad3bc  jnb r5.0x5,0x0ad3d2
0ad3c0  mov r4,[r1]
0ad3c2  mov r5,[r4]
0ad3c4  bfldl r5,#0x10,#0x10
0ad3c8  mov [r4],r5
0ad3ca  movb RL6,#0x3
0ad3cc  bset 0xfd32.0xc
0ad3ce  jmpa cc_UC,0x0ad4b2
0ad3d2  LAB_0ad3d2: jnb 0xfdaa.0xe,0x0ad3f0
0ad3d6  mov r4,[r1]
0ad3d8  mov r5,[r4]
0ad3da  bfldl r5,#0x20,#0x20
0ad3de  mov [r4],r5
0ad3e0  mov r4,[r1]
0ad3e2  mov r5,[r4]
0ad3e4  bfldl r5,#0x10,#0x10
0ad3e8  mov [r4],r5
0ad3ea  movb RL6,#0x3
0ad3ec  bset 0xfd32.0xc
0ad3ee  jmpr cc_UC,0x0ad4b2
0ad3f0  LAB_0ad3f0: movb RL6,#0x0
0ad3f2  jmpr cc_UC,0x0ad4b2
0ad3f4  LAB_0ad3f4: jnb 0xfdaa.0xe,0x0ad42c
0ad3f8  mov r15,#0x0
0ad3fa  bset r9.0x0
0ad3fc  jmpr cc_UC,0x0ad414
0ad3fe  LAB_0ad3fe: mov r4,r15
0ad400  shl r4,#0x2
0ad402  sub r4,r15
0ad404  shl r4,#0x3
0ad406  mov r5,[r4+#0x603c]
0ad40a  mov r4,[r5]
0ad40c  jnb r4.0x5,0x0ad412
0ad410  bclr r9.0x0
0ad412  LAB_0ad412: add r15,#0x1
0ad414  LAB_0ad414: movbz r4,0xf3e9
0ad418  cmp r15,r4
0ad41a  jmpr cc_NC,0x0ad420
0ad41c  jb r9.0x0,0x0ad3fe
0ad420  LAB_0ad420: jnb r9.0x0,0x0ad428
0ad424  movb RL6,#0x2
0ad426  jmpr cc_UC,0x0ad4b2
0ad428  LAB_0ad428: movb RL6,#0x3
0ad42a  jmpr cc_UC,0x0ad4b2
0ad42c  LAB_0ad42c: mov r15,#0x0
0ad42e  jmpr cc_UC,0x0ad454
0ad430  LAB_0ad430: mov r1,#0x603c
0ad434  mov r4,r15
0ad436  shl r4,#0x2
0ad438  sub r4,r15
0ad43a  shl r4,#0x3
0ad43c  add r1,r4
0ad43e  mov r4,[r1]
0ad440  mov r5,[r4]
0ad442  and r5,#0xffdf
0ad446  mov [r4],r5
0ad448  mov r4,[r1]
0ad44a  mov r5,[r4]
0ad44c  and r5,#0xffef
0ad450  mov [r4],r5
0ad452  add r15,#0x1
0ad454  LAB_0ad454: movbz r4,0xf3e9
0ad458  cmp r15,r4
0ad45a  jmpr cc_C,0x0ad430
0ad45c  movb RL6,#0x3
0ad45e  bset 0xfd32.0xc
0ad460  jmpr cc_UC,0x0ad4b2
0ad462  LAB_0ad462: mov r1,#0x603c
0ad466  mov r4,r13
0ad468  shl r4,#0x2
0ad46a  sub r4,r13
0ad46c  shl r4,#0x3
0ad46e  add r1,r4
0ad470  mov r4,[r1]
0ad472  mov r5,[r4]
0ad474  jnb r5.0x5,0x0ad492
0ad478  mov r4,[r1]
0ad47a  mov r5,[r4]
0ad47c  and r5,#0xffdf
0ad480  mov [r4],r5
0ad482  mov r4,[r1]
0ad484  mov r5,[r4]
0ad486  and r5,#0xffef
0ad48a  mov [r4],r5
0ad48c  movb RL6,#0x3
0ad48e  bset 0xfd32.0xc
0ad490  jmpr cc_UC,0x0ad4b2
0ad492  LAB_0ad492: movb RL6,#0x0
0ad494  jmpr cc_UC,0x0ad4b2
0ad496  LAB_0ad496: mov r4,r13
0ad498  shl r4,#0x2
0ad49a  sub r4,r13
0ad49c  shl r4,#0x3
0ad49e  mov r5,[r4+#0x603c]
0ad4a2  mov r4,[r5]
0ad4a4  jnb r4.0x5,0x0ad4ac
0ad4a8  movb RL6,#0x1
0ad4aa  jmpr cc_UC,0x0ad4b2
0ad4ac  LAB_0ad4ac: movb RL6,#0x0
0ad4ae  jmpr cc_UC,0x0ad4b2
0ad4b0  LAB_0ad4b0: movb RL6,#0x0
0ad4b2  LAB_0ad4b2: movb RL4,RL6
0ad4b4  mov r6,[r0+]
0ad4b6  mov r9,[r0+]
0ad4b8  rets
*/
