// obd_dtc_read_filtered @ 0af33c  (144 bytes)

/* Iterates stored slots 0..0xC3D0-1, filters via 0ae684 and emits matching DTCs via 0aec1e into
   caller buffer (used by Mode $03/$07 0bd9aa/0bda36) */

char obd_dtc_read_filtered
               (undefined2 param_1,undefined1 param_2,undefined2 param_3,ushort param_4,
               undefined2 unaff_00000000)

{
  byte bVar1;
  undefined1 uVar2;
  ushort uVar3;
  char cVar4;
  char cVar5;
  byte bVar6;
  short sVar7;
  
  DAT_00e140 = (char)param_3;
  DAT_00e141 = 0;
  DAT_00cafa = unaff_00000000;
  DAT_00cafc = unaff_00000000;
  cVar5 = '\0';
  *(undefined1 *)((uint3)(param_4 & 0x3fff) + 0xf0000) = 0;
  sVar7 = -0x3c16;
  for (bVar6 = 0; bVar1 = v_obd_dtc_slot_cnt, cVar4 = cVar5, bVar6 < bVar1; bVar6 = bVar6 + 1) {
    obd_slot_filter_match(sVar7,param_1,param_3);
    uVar3 = PSW;
    if ((uVar3 & 0x40) != 0) {
      cVar4 = obd_slot_emit_dtcs(sVar7,0,param_2,1);
      if (cVar4 == '\x02') break;
      if (cVar4 != '\x01') {
        cVar4 = cVar5;
      }
    }
    cVar5 = cVar4;
    sVar7 = sVar7 + 10;
  }
  uVar2 = DAT_00e141;
  *(undefined1 *)((uint3)(param_4 & 0x3fff) + 0xf0000) = uVar2;
  return cVar4;
}


/* ---- disassembly ----
0af33c  mov [-r0],r15
0af33e  mov [-r0],r14
0af340  mov [-r0],r13
0af342  mov [-r0],r12
0af344  mov [-r0],r9
0af346  mov [-r0],r8
0af348  mov [-r0],r7
0af34a  mov [-r0],r6
0af34c  mov r4,r14
0af34e  movb 0xe140,RL4
0af352  movb 0xe141,0xff1c
0af356  mov r4,[r0+#0x10]
0af35a  mov 0xcafa,r4
0af35e  mov r5,[r0+#0x10]
0af362  mov 0xcafc,r5
0af366  movb RL7,#0x0
0af368  mov r8,#0x0
0af36a  movb RL4,#0x0
0af36c  movb [r15],RL4
0af36e  mov r9,#0xc3ea
0af372  jmpr cc_UC,0x0af3ac
0af374  LAB_0af374: mov r12,r9
0af376  mov r13,[r0+#0x8]
0af37a  calls 0x0ae684
0af37e  jnb 0xff10.0x6,0x0af3a2
0af382  mov r12,r9
0af384  mov r13,#0x0
0af386  movb RL4,[r0+#0xa]
0af38a  movbz r14,RL4
0af38c  mov r15,#0x1
0af38e  calls 0x0aec1e
0af392  movb RL6,RL4
0af394  cmpb RL6,#0x2
0af396  jmpr cc_NE,0x0af39c
0af398  movb RL7,RL6
0af39a  jmpr cc_UC,0x0af3b4
0af39c  LAB_0af39c: cmpb RL6,#0x1
0af39e  jmpr cc_NE,0x0af3a2
0af3a0  movb RL7,RL6
0af3a2  LAB_0af3a2: mov r4,r8
0af3a4  addb RL4,#0x1
0af3a6  mov r8,r4
0af3a8  add r9,#0xa
0af3ac  LAB_0af3ac: mov r4,r8
0af3ae  cmpb RL4,0xc3d0
0af3b2  jmpr cc_C,0x0af374
0af3b4  LAB_0af3b4: mov r4,[r0+#0xe]
0af3b8  movb [r4],0xe141
0af3bc  movb RL4,RL7
0af3be  mov r6,[r0+]
0af3c0  mov r7,[r0+]
0af3c2  mov r8,[r0+]
0af3c4  mov r9,[r0+]
0af3c6  add r0,#0x8
0af3ca  rets
*/
