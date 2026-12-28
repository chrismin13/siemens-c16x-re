// obd_fault_alloc_slot @ 0b7850  (276 bytes)

/* Makes a new fault memory slot and returns its number (0b6cae, 0b7070, 0b727e). If all 10 are in
   use, throws out the most faded one (lowest +9 below the larger of 702cc and 702cd); if none has
   faded, the first one that is not failing now (+6 = 0); if every slot is failing, returns 0xFF and
   the new fault is not stored. Then fills in the fault number, DTC, symptom, time stamp and
   snapshot (0b79fc) and counts 0xC81A up */

byte obd_fault_alloc_slot(byte param_1,byte param_2)

{
  ushort uVar1;
  short sVar2;
  short sVar3;
  byte bVar4;
  char cVar5;
  byte bVar6;
  undefined2 local_6;
  
  if (9 < v_flt_count) {
    cVar5 = '\0';
    bVar6 = c_flt_aging_cycles;
    if (c_flt_aging_cycles_b < c_flt_aging_cycles) {
      bVar6 = c_flt_aging_cycles_b;
    }
    local_6 = 0;
    bVar4 = bVar6;
    do {
      uVar1 = local_6 * 0x20 + 0xd203;
      if ((*(byte *)((uint3)(uVar1 & 0x3fff) + 0x70000) < bVar4) &&
         (*(char *)((uint3)(uVar1 & 0x3fff) + 0x70000) != '\0')) {
        bVar4 = *(byte *)((uint3)(uVar1 & 0x3fff) + 0x70000);
        cVar5 = (char)local_6;
      }
      local_6 = local_6 + 1;
    } while (local_6 < 10);
    if ((cVar5 == '\0') && (bVar4 == bVar6)) {
      local_6 = 0;
      do {
        if (*(char *)((uint3)(local_6 << 5) + 0xd200) == '\0') {
          cVar5 = (char)local_6;
          goto LAB_0b78c6;
        }
        local_6 = local_6 + 1;
      } while (local_6 < 10);
    }
    else {
LAB_0b78c6:
      bVar4 = 0;
    }
    if (bVar4 != 0) {
      return 0xff;
    }
    obd_fault_delete_slot(cVar5);
  }
  sVar3 = (ushort)v_flt_count * 0x20;
  uVar1 = (ushort)param_1 * 8 + 0x8e90;
  *(byte *)((uint3)(sVar3 + 0xd1faU & 0x3fff) + 0x70000) = param_1;
  sVar2 = (ushort)*(byte *)((uint3)(*(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) & 0x3fff) +
                           0x70000) * 0x100 +
          (ushort)*(byte *)((uint3)(*(short *)((uint3)(uVar1 & 0x3fff) + 0x70000) + 1U & 0x3fff) +
                           0x70000) +
          (ushort)*(byte *)((uint3)((ushort)param_1 * 8 + 0x8e96 & 0x3fff) + 0x70000);
  local_6._1_1_ = (undefined1)((ushort)sVar2 >> 8);
  *(undefined1 *)((uint3)(sVar3 + 0xd206U & 0x3fff) + 0x70000) = local_6._1_1_;
  local_6._0_1_ = (char)sVar2;
  *(char *)((uint3)(sVar3 + 0xd205U & 0x3fff) + 0x70000) = (char)local_6;
  *(byte *)((uint3)(sVar3 + 0xd1fcU & 0x3fff) + 0x70000) = param_2;
  *(undefined1 *)((uint3)(sVar3 + 0xd1fbU & 0x3fff) + 0x70000) =
       *(undefined1 *)((uint3)param_1 + 0x91248);
  if (param_2 != 0) {
    *(undefined1 *)((uint3)(sVar3 + 0xd1fdU & 0x3fff) + 0x70000) =
         *(undefined1 *)
          ((uint3)(*(short *)((uint3)(uVar1 & 0x3fff) + 0x70000) + 7 + (ushort)param_2 & 0x3fff) +
          0x70000);
  }
  *(undefined1 *)((uint3)(sVar3 + 0xd207U & 0x3fff) + 0x70000) = (undefined1)DAT_00d1f6;
  *(undefined1 *)((uint3)((short)&m_o2_up_ri_to_htr_diag_data + sVar3 & 0x3fff) + 0x70000) =
       DAT_00d1f6._1_1_;
  obd_freeze_frame_fill();
  bVar6 = v_flt_count;
  v_flt_count = v_flt_count + 1;
  return bVar6;
}


/* ---- disassembly ----
0b7850  mov [-r0],r7
0b7852  mov [-r0],r6
0b7854  sub r0,#0x2
0b7856  mov r6,r13
0b7858  mov r7,r12
0b785a  movb RL1,0xc81a
0b785e  cmpb RL1,#0xa
0b7862  jmpa cc_C,0x0b78de
0b7866  movb RL2,#0x0
0b7868  movb RL3,0x2cd
0b786c  cmpb RL3,0x2cc
0b7870  jmpr cc_C,0x0b7876
0b7872  movb RL3,0x2cc
0b7876  LAB_0b7876: movb RL1,RL3
0b7878  mov r12,#0x0
0b787a  mov [r0],r12
0b787c  LAB_0b787c: mov r12,#0xd203
0b7880  mov r13,[r0]
0b7882  shl r13,#0x5
0b7884  add r12,r13
0b7886  movb RL4,[r12]
0b7888  cmpb RL4,RL1
0b788a  jmpr cc_NC,0x0b7894
0b788c  movb RL4,[r12]
0b788e  jmpr cc_EQ,0x0b7894
0b7890  movb RL2,[r0]
0b7892  movb RL1,[r12]
0b7894  LAB_0b7894: mov r12,[r0]
0b7896  add r12,#0x1
0b7898  mov [r0],r12
0b789a  cmp r12,#0xa
0b789e  jmpr cc_C,0x0b787c
0b78a0  cmpb RL2,#0x0
0b78a2  jmpr cc_NE,0x0b78c6
0b78a4  cmpb RL1,RL3
0b78a6  jmpr cc_NE,0x0b78c6
0b78a8  mov r13,#0x0
0b78aa  mov [r0],r13
0b78ac  LAB_0b78ac: mov r12,[r0]
0b78ae  shl r12,#0x5
0b78b0  movb RL3,[r12+#0xd200]
0b78b4  jmpr cc_EQ,0x0b78c4
0b78b6  mov r12,[r0]
0b78b8  add r12,#0x1
0b78ba  mov [r0],r12
0b78bc  cmp r12,#0xa
0b78c0  jmpr cc_C,0x0b78ac
0b78c2  jmpr cc_UC,0x0b78ca
0b78c4  LAB_0b78c4: movb RL2,[r0]
0b78c6  LAB_0b78c6: movb RL1,0xff1c
0b78ca  LAB_0b78ca: cmpb RL1,#0x0
0b78cc  jmpr cc_EQ,0x0b78d6
0b78ce  movb RL4,0xff1e
0b78d2  jmpa cc_UC,0x0b795c
0b78d6  LAB_0b78d6: mov r2,r2
0b78d8  movbz r12,RL2
0b78da  calls 0x0b7964
0b78de  LAB_0b78de: mov r13,#0xd1fa
0b78e2  movbz r12,0xc81a
0b78e6  shl r12,#0x5
0b78e8  add r13,r12
0b78ea  mov r12,#0x8e90
0b78ee  movbz r14,RL7
0b78f0  shl r14,#0x3
0b78f2  add r12,r14
0b78f4  movb [r13],RL7
0b78f6  mov r14,[r12]
0b78f8  movb RL1,[r14+#0x1]
0b78fc  movbz r14,RL1
0b78fe  mov r15,[r12]
0b7900  movb RL1,[r15]
0b7902  movbz r15,RL1
0b7904  shl r15,#0x8
0b7906  add r15,r14
0b7908  movb RL1,[r12+#0x6]
0b790c  movbz r14,RL1
0b790e  add r15,r14
0b7910  mov [r0],r15
0b7912  movb RL1,[r0+#0x1]
0b7916  movb [r13+#0xc],RL1
0b791a  movb RL1,[r0]
0b791c  movb [r13+#0xb],RL1
0b7920  movb [r13+#0x2],RL6
0b7924  movbz r7,RL7
0b7926  movb RL1,[r7+#0x9248]
0b792a  movb [r13+#0x1],RL1
0b792e  cmpb RL6,#0x0
0b7930  jmpr cc_EQ,0x0b7940
0b7932  mov r7,[r12]
0b7934  add r7,#0x7
0b7936  movbz r6,RL6
0b7938  add r7,r6
0b793a  movb RL6,[r7]
0b793c  movb [r13+#0x3],RL6
0b7940  LAB_0b7940: movb RL6,0xd1f6
0b7944  movb [r13+#0xd],RL6
0b7948  movb RL6,0xd1f7
0b794c  movb [r13+#0xe],RL6
0b7950  calls 0x0b79fc
0b7954  movb RL4,0xc81a
0b7958  subb 0xc81a,0xff1e
0b795c  LAB_0b795c: add r0,#0x2
0b795e  mov r6,[r0+]
0b7960  mov r7,[r0+]
0b7962  rets
*/
