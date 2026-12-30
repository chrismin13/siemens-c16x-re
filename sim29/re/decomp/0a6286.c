// can_rx_4b0_abs_wss @ 0a6286  (248 bytes)

/* CAN1 RX 0x4B0 (api[4]): unpacks 4 ABS wheel speeds (0xC938..0xC93F), checks 0xFFFF wheel faults
   (0xC94A.2/.3), averages front (or fallback rear) pair minus 10000 -> 0xC95C */

void can_rx_4b0_abs_wss(void)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  undefined1 uVar5;
  undefined1 uVar6;
  ushort uVar7;
  undefined2 uVar8;
  ushort local_c;
  
  uVar1 = v_sys_cfg_flags;
  if ((uVar1 & 0x200) == 0) {
    uVar6 = DAT_00c939;
    uVar5 = DAT_00c938;
    uVar1 = CONCAT11(uVar5,uVar6);
    uVar6 = DAT_00c93b;
    uVar5 = DAT_00c93a;
    uVar2 = CONCAT11(uVar5,uVar6);
    uVar6 = DAT_00c93d;
    uVar5 = DAT_00c93c;
    uVar3 = CONCAT11(uVar5,uVar6);
    uVar6 = DAT_00c93f;
    uVar5 = DAT_00c93e;
    uVar4 = CONCAT11(uVar5,uVar6);
    uVar7 = v_o2_vss_flags;
    if ((uVar7 & 0x8000) == 0) {
      v_can_abs_vss = 0xffff;
    }
    else {
      if ((uVar1 == 0xffff) || (uVar2 == 0xffff)) {
        uVar7 = v_can_rx_flags_c;
        v_can_rx_flags_c = uVar7 | 4;
        if ((uVar3 == 0xffff) || (uVar4 == 0xffff)) {
          uVar7 = v_can_rx_flags_c;
          v_can_rx_flags_c = uVar7 | 8;
        }
        else {
          uVar7 = v_can_rx_flags_c;
          v_can_rx_flags_c = uVar7 & 0xfff7;
        }
      }
      else {
        uVar7 = v_can_rx_flags_c;
        v_can_rx_flags_c = uVar7 & 0xfffb;
        uVar7 = v_can_rx_flags_c;
        v_can_rx_flags_c = uVar7 & 0xfff7;
      }
      uVar7 = v_can_rx_flags_c;
      if ((uVar7 & 8) == 0) {
        uVar7 = v_can_rx_flags_c;
        if ((uVar7 & 4) == 0) {
          local_c = uVar1 + uVar2 >> 1 | (ushort)CARRY2(uVar1,uVar2) << 0xf;
        }
        else {
          local_c = uVar3 + uVar4 >> 1 | (ushort)CARRY2(uVar3,uVar4) << 0xf;
        }
        uVar8 = lib_sub_u32_sat_u16(local_c,0,10000,0);
        v_can_abs_vss = uVar8;
      }
      else {
        v_can_abs_vss = 0xffff;
      }
    }
  }
  return;
}


/* ---- disassembly ----
0a6286  mov [-r0],r9
0a6288  mov [-r0],r8
0a628a  mov [-r0],r7
0a628c  mov [-r0],r6
0a628e  sub r0,#0x4
0a6290  jnb 0xfdf4.0x9,0x0a6298
0a6294  jmpa cc_UC,0x0a6372
0a6298  LAB_0a6298: movbz r6,0xc939
0a629c  movbz r4,0xc938
0a62a0  shl r4,#0x8
0a62a2  or r6,r4
0a62a4  movbz r7,0xc93b
0a62a8  movbz r4,0xc93a
0a62ac  shl r4,#0x8
0a62ae  or r7,r4
0a62b0  movbz r8,0xc93d
0a62b4  movbz r4,0xc93c
0a62b8  shl r4,#0x8
0a62ba  or r8,r4
0a62bc  movbz r9,0xc93f
0a62c0  movbz r4,0xc93e
0a62c4  shl r4,#0x8
0a62c6  or r9,r4
0a62c8  jnb 0xfd8a.0xf,0x0a633e
0a62cc  cmp r6,#0xffff
0a62d0  jmpr cc_EQ,0x0a62d8
0a62d2  cmp r7,#0xffff
0a62d6  jmpr cc_NE,0x0a62fc
0a62d8  LAB_0a62d8: mov r4,#0x4
0a62da  or 0xc94a,r4
0a62de  cmp r8,#0xffff
0a62e2  jmpr cc_EQ,0x0a62ea
0a62e4  cmp r9,#0xffff
0a62e8  jmpr cc_NE,0x0a62f2
0a62ea  LAB_0a62ea: mov r4,#0x8
0a62ec  or 0xc94a,r4
0a62f0  jmpr cc_UC,0x0a630c
0a62f2  LAB_0a62f2: mov r4,#0xfff7
0a62f6  and 0xc94a,r4
0a62fa  jmpr cc_UC,0x0a630c
0a62fc  LAB_0a62fc: mov r4,#0xfffb
0a6300  and 0xc94a,r4
0a6304  mov r4,#0xfff7
0a6308  and 0xc94a,r4
0a630c  LAB_0a630c: mov r4,0xc94a
0a6310  jb r4.0x3,0x0a6338
0a6314  mov r5,0xc94a
0a6318  jnb r5.0x2,0x0a6344
0a631c  mov r4,r8
0a631e  mov r5,#0x0
0a6320  mov r10,r9
0a6322  mov r11,#0x0
0a6324  add r4,r10
0a6326  addc r5,r11
0a6328  shr r4,#0x1
0a632a  bmov r4.0xf,r5.0x0
0a632e  shr r5,#0x1
0a6330  mov [r0],r4
0a6332  mov [r0+#0x2],r5
0a6336  jmpr cc_UC,0x0a635e
0a6338  LAB_0a6338: mov 0xc95c,0xff1e
0a633c  jmpr cc_UC,0x0a6372
0a633e  LAB_0a633e: mov 0xc95c,0xff1e
0a6342  jmpr cc_UC,0x0a6372
0a6344  LAB_0a6344: mov r4,r6
0a6346  mov r5,#0x0
0a6348  mov r10,r7
0a634a  mov r11,#0x0
0a634c  add r4,r10
0a634e  addc r5,r11
0a6350  shr r4,#0x1
0a6352  bmov r4.0xf,r5.0x0
0a6356  shr r5,#0x1
0a6358  mov [r0],r4
0a635a  mov [r0+#0x2],r5
0a635e  LAB_0a635e: mov r12,[r0]
0a6360  mov r13,[r0+#0x2]
0a6364  mov r14,#0x2710
0a6368  mov r15,#0x0
0a636a  calls 0x099032
0a636e  mov 0xc95c,r4
0a6372  LAB_0a6372: add r0,#0x4
0a6374  mov r6,[r0+]
0a6376  mov r7,[r0+]
0a6378  mov r8,[r0+]
0a637a  mov r9,[r0+]
0a637c  rets
*/
