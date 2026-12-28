// FUN_0ceb7a @ 0ceb7a  (576 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined2 FUN_0ceb7a(undefined2 param_1)

{
  char cVar1;
  ushort uVar2;
  undefined1 uVar3;
  ushort uVar4;
  short sVar5;
  undefined2 uVar6;
  ushort unaff_r7;
  undefined2 uVar7;
  short unaff_r9;
  
  uVar7 = 0x10;
  if ((char)param_1 == '\0') {
    unaff_r9 = (short)&DAT_00ce28;
    unaff_r7 = (ushort)&DAT_00c356;
  }
  uVar2 = DAT_00fd30;
  if ((uVar2 & 0x2000) == 0) {
    DAT_00f6d6 = 0xffff;
    *(undefined2 *)(uint3)(unaff_r9 + 0x1aa) = 0;
    *(undefined1 *)(uint3)(unaff_r9 + 0x1ae) = 0;
    *(ushort *)(uint3)(unaff_r9 + 0x1a6U) = *(ushort *)(uint3)(unaff_r9 + 0x1a6U) & 0xffdf;
    *(undefined1 *)(uint3)(unaff_r9 + 0x1a8) = 2;
  }
  else {
    uVar2 = unaff_r9 + 0x1a8;
    cVar1 = *(char *)(uint3)uVar2;
    if (cVar1 != '\x01') {
      if (cVar1 == '\x02') {
        *(undefined2 *)(uint3)(unaff_r9 + 0x1aa) = *(undefined2 *)(uint3)(unaff_r9 + 0xb8U);
        *(undefined2 *)(uint3)(unaff_r9 + 0x1ac) = *(undefined2 *)(uint3)(unaff_r9 + 0xb8U);
        uVar6 = DAT_00d0da;
        DAT_00f6d6 = uVar6;
        *(undefined1 *)(uint3)(unaff_r9 + 0x1ae) = 0;
        *(undefined2 *)(uint3)(unaff_r9 + 0x1b4) = 0;
        *(undefined1 *)(uint3)(unaff_r9 + 0x1b2) = 0;
        *(undefined1 *)(uint3)uVar2 = 4;
      }
      else if (cVar1 == '\x04') {
        uVar4 = DAT_00d0da;
        if ((_DAT_001b92 < uVar4) && (uVar4 < _DAT_001b8e)) {
          if (_DAT_0021aa < *(ushort *)(uint3)(unaff_r9 + 0x1aa)) {
            uVar4 = FUN_098bee(*(undefined2 *)(uint3)(unaff_r9 + 0x1aa),DAT_001a0e);
            if (*(ushort *)(uint3)(unaff_r9 + 0xb8) < uVar4) {
              *(undefined1 *)(uint3)uVar2 = 8;
            }
          }
          else {
            *(undefined1 *)(uint3)uVar2 = 1;
          }
        }
      }
      else if (cVar1 == '\b') {
        uVar4 = FUN_09854e(*(undefined2 *)(uint3)(unaff_r9 + 0x1ac),_DAT_0021a0);
        if (*(ushort *)(uint3)(unaff_r9 + 0xb8) < uVar4) {
          *(undefined2 *)(uint3)(unaff_r9 + 0x1ac) = *(undefined2 *)(uint3)(unaff_r9 + 0xb8);
          uVar4 = FUN_098bee(*(undefined2 *)(uint3)(unaff_r9 + 0x1aa),DAT_001a0f);
          if (uVar4 < *(ushort *)(uint3)(unaff_r9 + 0xb8)) {
            uVar2 = unaff_r9 + 0x1ae;
            if (*(char *)(uint3)uVar2 != -1) {
              *(char *)(uint3)uVar2 = *(char *)(uint3)uVar2 + '\x01';
            }
            uVar2 = DAT_00d0da;
            uVar4 = DAT_00f6d6;
            if (uVar2 < uVar4) {
              DAT_00f6d6 = uVar2;
            }
          }
          else {
            *(undefined1 *)(uint3)uVar2 = 0x10;
          }
        }
        else {
          *(undefined1 *)(uint3)uVar2 = 1;
        }
      }
      else if (cVar1 == '\x10') {
        uVar4 = unaff_r9 + 0x1a6;
        if ((*(ushort *)(uint3)uVar4 & 0x20) == 0) {
          *(ushort *)(uint3)uVar4 = *(ushort *)(uint3)uVar4 | 0x20;
          if (*(char *)(uint3)(unaff_r9 + 0x1af) != -1) {
            *(char *)(uint3)(unaff_r9 + 0x1afU) = *(char *)(uint3)(unaff_r9 + 0x1afU) + '\x01';
          }
          uVar6 = DAT_00f6d6;
          FUN_09749e(0x462,0x3d,uVar6,param_1);
          uVar6 = DAT_00f6d6;
          sVar5 = FUN_098116(0x76a2,uVar6);
          uVar6 = FUN_098770(*(undefined1 *)(uint3)(unaff_r9 + 0x1ae),sVar5 << 8);
          *(undefined2 *)(uint3)(unaff_r9 + 0x1b4) = uVar6;
          uVar6 = FUN_09854e(*(undefined2 *)(uint3)(unaff_r9 + 0x1b0),
                             *(undefined2 *)(uint3)(unaff_r9 + 0x1b4));
          *(undefined2 *)(uint3)(unaff_r9 + 0x1b0) = uVar6;
          uVar3 = FUN_098842(*(ushort *)(uint3)(unaff_r9 + 0x1b0) >> 1,
                             (ushort)*(byte *)(uint3)(unaff_r9 + 0x1af) << 8);
          *(undefined1 *)(uint3)(unaff_r9 + 0x1b2) = uVar3;
        }
        *(undefined1 *)(uint3)uVar2 = 0x20;
      }
      else if (cVar1 == ' ') {
        if (*(byte *)(uint3)(unaff_r9 + 0x1af) < DAT_001de4) {
          *(undefined1 *)(uint3)uVar2 = 1;
        }
        else {
          if (*(byte *)(uint3)(unaff_r9 + 0x1b2U) < DAT_001934) {
            uVar7 = 0xb0;
          }
          else {
            uVar7 = 0x74;
          }
          *(undefined1 *)(uint3)unaff_r7 = *(undefined1 *)(uint3)(unaff_r9 + 0x1b2U);
        }
      }
      else {
        *(undefined1 *)(uint3)uVar2 = 1;
      }
    }
  }
  return uVar7;
}


/* ---- disassembly ----
0ceb7a  mov [-r0],r12
0ceb7c  mov [-r0],r9
0ceb7e  mov [-r0],r8
0ceb80  mov [-r0],r7
0ceb82  mov [-r0],r6
0ceb84  mov r8,#0x10
0ceb88  mov r4,r12
0ceb8a  cmpb RL4,#0x0
0ceb8c  jmpr cc_NE,0x0ceb96
0ceb8e  mov r9,#0xce28
0ceb92  mov r7,#0xc356
0ceb96  LAB_0ceb96: jb 0xfd30.0xd,0x0ceb9e
0ceb9a  jmpa cc_UC,0x0ced88
0ceb9e  LAB_0ceb9e: mov r6,r9
0ceba0  add r6,#0x1a8
0ceba4  movb RL4,[r6]
0ceba6  cmpb RL4,#0x1
0ceba8  jmpa cc_EQ,0x0cedac
0cebac  cmpb RL4,#0x2
0cebae  jmpr cc_EQ,0x0cebce
0cebb0  cmpb RL4,#0x4
0cebb2  jmpr cc_EQ,0x0cec02
0cebb4  cmpb RL4,#0x8
0cebb8  jmpr cc_EQ,0x0cec4a
0cebba  cmpb RL4,#0x10
0cebbe  jmpa cc_EQ,0x0cecbc
0cebc2  cmpb RL4,#0x20
0cebc6  jmpa cc_EQ,0x0ced56
0cebca  jmpa cc_UC,0x0ced82
0cebce  LAB_0cebce: mov r1,r9
0cebd0  add r1,#0xb8
0cebd4  mov r4,[r1]
0cebd6  mov [r9+#0x1aa],r4
0cebda  mov r4,[r1]
0cebdc  mov [r9+#0x1ac],r4
0cebe0  mov r4,0xd0da
0cebe4  mov 0xf6d6,r4
0cebe8  movb RL4,#0x0
0cebea  movb [r9+#0x1ae],RL4
0cebee  mov r4,#0x0
0cebf0  mov [r9+#0x1b4],r4
0cebf4  movb RL4,#0x0
0cebf6  movb [r9+#0x1b2],RL4
0cebfa  movb RL4,#0x4
0cebfc  movb [r6],RL4
0cebfe  jmpa cc_UC,0x0cedac
0cec02  LAB_0cec02: mov r4,0xd0da
0cec06  cmp r4,0x1b92
0cec0a  jmpa cc_ULE,0x0cedac
0cec0e  cmp r4,0x1b8e
0cec12  jmpa cc_NC,0x0cedac
0cec16  mov r5,r9
0cec18  add r5,#0x1aa
0cec1c  mov r2,[r5]
0cec1e  cmp r2,0x21aa
0cec22  jmpr cc_ULE,0x0cec42
0cec24  mov r12,[r9+#0x1aa]
0cec28  movbz r13,0x1a0e
0cec2c  calls 0x098bee
0cec30  mov r5,[r9+#0xb8]
0cec34  cmp r5,r4
0cec36  jmpa cc_NC,0x0cedac
0cec3a  movb RL4,#0x8
0cec3c  movb [r6],RL4
0cec3e  jmpa cc_UC,0x0cedac
0cec42  LAB_0cec42: movb RL4,#0x1
0cec44  movb [r6],RL4
0cec46  jmpa cc_UC,0x0cedac
0cec4a  LAB_0cec4a: mov r4,r9
0cec4c  add r4,#0x1ac
0cec50  mov r12,[r4]
0cec52  mov r13,0x21a0
0cec56  calls 0x09854e
0cec5a  mov r5,r9
0cec5c  add r5,#0xb8
0cec60  mov r2,[r5]
0cec62  cmp r2,r4
0cec64  jmpr cc_NC,0x0cecb4
0cec66  mov r4,[r9+#0xb8]
0cec6a  mov [r9+#0x1ac],r4
0cec6e  mov r12,[r9+#0x1aa]
0cec72  movbz r13,0x1a0f
0cec76  calls 0x098bee
0cec7a  mov r5,[r9+#0xb8]
0cec7e  cmp r5,r4
0cec80  jmpr cc_ULE,0x0cecaa
0cec82  mov r1,r9
0cec84  add r1,#0x1ae
0cec88  movb RL4,[r1]
0cec8a  cmpb RL4,#0xff
0cec8e  jmpr cc_NC,0x0cec96
0cec90  movb RL4,[r1]
0cec92  addb RL4,#0x1
0cec94  movb [r1],RL4
0cec96  LAB_0cec96: mov r4,0xd0da
0cec9a  cmp r4,0xf6d6
0cec9e  jmpa cc_NC,0x0cedac
0ceca2  mov 0xf6d6,r4
0ceca6  jmpa cc_UC,0x0cedac
0cecaa  LAB_0cecaa: movb RL4,#0x10
0cecae  movb [r6],RL4
0cecb0  jmpa cc_UC,0x0cedac
0cecb4  LAB_0cecb4: movb RL4,#0x1
0cecb6  movb [r6],RL4
0cecb8  jmpa cc_UC,0x0cedac
0cecbc  LAB_0cecbc: mov r1,r9
0cecbe  add r1,#0x1a6
0cecc2  mov r4,[r1]
0cecc4  and r4,#0x20
0cecc8  cmp r4,#0x0
0cecca  jmpr cc_NE,0x0ced4e
0ceccc  mov r4,[r1]
0cecce  or r4,#0x20
0cecd2  mov [r1],r4
0cecd4  mov r4,r9
0cecd6  add r4,#0x1af
0cecda  movb RL5,[r4]
0cecdc  cmpb RL5,#0xff
0cece0  jmpr cc_NC,0x0cecee
0cece2  mov r4,r9
0cece4  add r4,#0x1af
0cece8  movb RL5,[r4]
0cecea  addb RL5,#0x1
0cecec  movb [r4],RL5
0cecee  LAB_0cecee: mov r12,#0x462
0cecf2  mov r13,#0x3d
0cecf6  mov r14,0xf6d6
0cecfa  calls 0x09749e
0cecfe  mov r12,#0x76a2
0ced02  mov r13,0xf6d6
0ced06  calls 0x098116
0ced0a  movbz r13,RL4
0ced0c  shl r13,#0x8
0ced0e  movb RL4,[r9+#0x1ae]
0ced12  movbz r12,RL4
0ced14  calls 0x098770
0ced18  mov r5,r9
0ced1a  add r5,#0x1b4
0ced1e  mov [r5],r4
0ced20  mov r4,r9
0ced22  add r4,#0x1b0
0ced26  mov r12,[r4]
0ced28  mov r13,[r9+#0x1b4]
0ced2c  calls 0x09854e
0ced30  mov r5,r9
0ced32  add r5,#0x1b0
0ced36  mov [r5],r4
0ced38  mov r12,[r9+#0x1b0]
0ced3c  shr r12,#0x1
0ced3e  movb RL4,[r9+#0x1af]
0ced42  movbz r13,RL4
0ced44  shl r13,#0x8
0ced46  calls 0x098842
0ced4a  movb [r9+#0x1b2],RL4
0ced4e  LAB_0ced4e: movb RL4,#0x20
0ced52  movb [r6],RL4
0ced54  jmpr cc_UC,0x0cedac
0ced56  LAB_0ced56: movb RL4,[r9+#0x1af]
0ced5a  cmpb RL4,0x1de4
0ced5e  jmpr cc_C,0x0ced7c
0ced60  mov r1,r9
0ced62  add r1,#0x1b2
0ced66  movb RL4,[r1]
0ced68  cmpb RL4,0x1934
0ced6c  jmpr cc_NC,0x0ced74
0ced6e  mov r8,#0xb0
0ced72  jmpr cc_UC,0x0ced78
0ced74  LAB_0ced74: mov r8,#0x74
0ced78  LAB_0ced78: movb [r7],[r1]
0ced7a  jmpr cc_UC,0x0cedac
0ced7c  LAB_0ced7c: movb RL4,#0x1
0ced7e  movb [r6],RL4
0ced80  jmpr cc_UC,0x0cedac
0ced82  LAB_0ced82: movb RL4,#0x1
0ced84  movb [r6],RL4
0ced86  jmpr cc_UC,0x0cedac
0ced88  LAB_0ced88: mov 0xf6d6,0xff1e
0ced8c  mov r4,#0x0
0ced8e  mov [r9+#0x1aa],r4
0ced92  movb RL4,#0x0
0ced94  movb [r9+#0x1ae],RL4
0ced98  mov r4,r9
0ced9a  add r4,#0x1a6
0ced9e  mov r5,[r4]
0ceda0  and r5,#0xffdf
0ceda4  mov [r4],r5
0ceda6  movb RL4,#0x2
0ceda8  movb [r9+#0x1a8],RL4
0cedac  LAB_0cedac: mov r4,r8
0cedae  mov r6,[r0+]
0cedb0  mov r7,[r0+]
0cedb2  mov r8,[r0+]
0cedb4  mov r9,[r0+]
0cedb6  add r0,#0x2
0cedb8  ret
*/
