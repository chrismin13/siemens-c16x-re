// obd_slot_mil_inc_eval @ 0b01e0  (292 bytes)

/* Advances slot MIL maturation counter (+8) by 0xF0CCE step up to 0xF0CCF threshold -> sets
   confirmed/MIL bits 0x280 (checks simcond 0b1c68 if 0xF225A!=0) */

void obd_slot_mil_inc_eval(ushort param_1)

{
  ushort uVar1;
  short sVar2;
  ushort uVar3;
  ushort uVar4;
  ushort uVar5;
  ushort local_e;
  
  uVar4 = (param_1 & 0xff) * 10;
  sVar2 = *(short *)((int3)&DAT_00c3ec + (uint3)uVar4);
  uVar5 = *(ushort *)
           ((uint3)(*(ushort *)((uint3)(ushort)(sVar2 * 10) + 0x9231c) & 0x3fff) + 0xf0000);
  uVar1 = *(ushort *)((uint3)(uVar4 + 0xc3ee & 0x3fff) + 0xf0000);
  local_e = uVar1;
  if (((((uVar5 & 0x100) != 0) && ((uVar5 & 0x20) != 0)) &&
      (uVar5 = v_obd_dc_mil_flags, (uVar5 & 1) != 0)) && ((uVar1 & 0x800) == 0)) {
    if (c_obd_simcond_en != '\0') {
      obd_simcond_is_tracked(sVar2,param_1);
      uVar5 = PSW;
      local_e = uVar1 & 0xf7ff | 0x800;
      if ((uVar5 & 0x40) != 0) goto LAB_0b02dc;
    }
    local_e = uVar1 & 0xf6ff | 0x800;
    if ((uVar1 & 0x80) == 0) {
      uVar3 = sVar2 * 10 + 0x631a;
      uVar5 = (ushort)*(byte *)((uint3)(uVar4 + 0xc3f2 & 0x3fff) + 0xf0000) +
              (ushort)*(byte *)((uint3)(ushort)(((short)(*(byte *)((uint3)(*(short *)((uint3)(uVar3 
                                                  & 0x3fff) + 0xf0000) + 0x10U & 0x3fff) + 0xf0000)
                                                  & 0xf0) >> 4) << 2) + 0xf0cce);
      uVar3 = (ushort)*(byte *)((uint3)(ushort)(((short)(*(byte *)((uint3)(*(short *)((uint3)(uVar3 
                                                  & 0x3fff) + 0xf0000) + 0x10U & 0x3fff) + 0xf0000)
                                                  & 0xf0) >> 4) << 2) + 0xf0ccf);
      if (uVar3 <= uVar5) {
        local_e = uVar1 & 0xf47f | 0xa80;
        uVar5 = uVar3;
      }
    }
    else {
      uVar5 = (ushort)*(byte *)((uint3)(ushort)(((short)(*(byte *)((uint3)(*(short *)((uint3)(ushort
                                                  )(sVar2 * 10) + 0x9231a) + 0x10U & 0x3fff) +
                                                  0xf0000) & 0xf0) >> 4) << 2) + 0xf0ccf);
    }
    *(char *)((uint3)(uVar4 + 0xc3f2 & 0x3fff) + 0xf0000) = (char)uVar5;
  }
LAB_0b02dc:
  if (((local_e & 0x200) != 0) || ((local_e & 0x100) != 0)) {
    local_e = local_e & 0xfbff;
  }
  *(ushort *)((uint3)(uVar4 + 0xc3ee & 0x3fff) + 0xf0000) = local_e;
  return;
}


/* ---- disassembly ----
0b01e0  mov [-r0],r12
0b01e2  mov [-r0],r9
0b01e4  mov [-r0],r8
0b01e6  mov [-r0],r7
0b01e8  mov [-r0],r6
0b01ea  sub r0,#0x4
0b01ec  mov r4,r12
0b01ee  movbz r4,RL4
0b01f0  mov r1,r4
0b01f2  shl r1,#0x2
0b01f4  add r1,r4
0b01f6  shl r1,#0x1
0b01f8  mov r9,[r1+#0xc3ec]
0b01fc  mov r4,r9
0b01fe  shl r4,#0x2
0b0200  add r4,r9
0b0202  shl r4,#0x1
0b0204  mov r5,[r4+#0x631c]
0b0208  mov r4,[r5]
0b020a  mov [r0+#0x2],r4
0b020e  mov r7,#0xc3ea
0b0212  add r7,r1
0b0214  mov r5,r7
0b0216  add r5,#0x4
0b0218  mov [r0],[r5]
0b021a  mov r2,[r0+#0x2]
0b021e  jnb r2.0x8,0x0b02dc
0b0222  mov r3,[r0+#0x2]
0b0226  jnb r3.0x5,0x0b02dc
0b022a  jnb 0xfd36.0x0,0x0b02dc
0b022e  mov r1,[r0]
0b0230  jb r1.0xb,0x0b02dc
0b0234  mov r2,[r0]
0b0236  bfldh r2,#0x8,#0x8
0b023a  mov [r0],r2
0b023c  movb RL4,0x225a
0b0240  cmpb RL4,#0x0
0b0242  jmpr cc_EQ,0x0b024e
0b0244  mov r12,r9
0b0246  calls 0x0b1c68
0b024a  jb 0xff10.0x6,0x0b02dc
0b024e  LAB_0b024e: mov r4,[r0]
0b0250  and r4,#0xfeff
0b0254  mov [r0],r4
0b0256  mov r5,[r0]
0b0258  jnb r5.0x7,0x0b027e
0b025c  mov r2,r9
0b025e  shl r2,#0x2
0b0260  add r2,r9
0b0262  shl r2,#0x1
0b0264  mov r3,[r2+#0x631a]
0b0268  movb RL4,[r3+#0x10]
0b026c  movbz r4,RL4
0b026e  and r4,#0xf0
0b0272  ashr r4,#0x4
0b0274  shl r4,#0x2
0b0276  movb RL5,[r4+#0xccf]
0b027a  movbz r8,RL5
0b027c  jmpr cc_UC,0x0b02d6
0b027e  LAB_0b027e: movb RL4,[r7+#0x8]
0b0282  movbz r8,RL4
0b0284  mov r1,#0x631a
0b0288  mov r4,r9
0b028a  shl r4,#0x2
0b028c  add r4,r9
0b028e  shl r4,#0x1
0b0290  add r1,r4
0b0292  mov r4,[r1]
0b0294  movb RL5,[r4+#0x10]
0b0298  movbz r4,RL5
0b029a  and r4,#0xf0
0b029e  ashr r4,#0x4
0b02a0  shl r4,#0x2
0b02a2  movb RL5,[r4+#0xcce]
0b02a6  movbz r4,RL5
0b02a8  add r8,r4
0b02aa  mov r4,[r1]
0b02ac  movb RL5,[r4+#0x10]
0b02b0  movbz r4,RL5
0b02b2  and r4,#0xf0
0b02b6  ashr r4,#0x4
0b02b8  shl r4,#0x2
0b02ba  movb RL6,[r4+#0xccf]
0b02be  movbz r1,RL6
0b02c0  cmp r8,r1
0b02c2  jmpr cc_C,0x0b02d6
0b02c4  mov r8,r1
0b02c6  mov r4,[r0]
0b02c8  bfldl r4,#0x80,#0x80
0b02cc  mov [r0],r4
0b02ce  mov r5,[r0]
0b02d0  bfldh r5,#0x2,#0x2
0b02d4  mov [r0],r5
0b02d6  LAB_0b02d6: mov r4,r8
0b02d8  movb [r7+#0x8],RL4
0b02dc  LAB_0b02dc: mov r4,[r0]
0b02de  jb r4.0x9,0x0b02e8
0b02e2  mov r5,[r0]
0b02e4  jnb r5.0x8,0x0b02f0
0b02e8  LAB_0b02e8: mov r4,[r0]
0b02ea  and r4,#0xfbff
0b02ee  mov [r0],r4
0b02f0  LAB_0b02f0: mov r4,r7
0b02f2  add r4,#0x4
0b02f4  mov [r4],[r0]
0b02f6  add r0,#0x4
0b02f8  mov r6,[r0+]
0b02fa  mov r7,[r0+]
0b02fc  mov r8,[r0+]
0b02fe  mov r9,[r0+]
0b0300  add r0,#0x2
0b0302  rets
*/
