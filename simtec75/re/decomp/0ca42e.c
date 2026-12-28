// lam_cat_osc_diag @ 0ca42e  (646 bytes)

/* called by lam_cat_mon_sm: catalyst O2-storage/inactivity monitor vs 0x71D74/0x71DBC, calls
   lam_o2_up_inact_rep (P0134 id 0x6C) */

void lam_cat_osc_diag(void)

{
  ushort uVar1;
  ushort uVar2;
  byte *pbVar3;
  short sVar4;
  undefined1 uVar5;
  char cVar6;
  char extraout_RH4;
  ushort uVar7;
  short sVar8;
  short sVar9;
  undefined1 extraout_RH4_00;
  undefined1 extraout_RH4_01;
  undefined2 uVar10;
  short unaff_r8;
  
  sVar4 = v_lam_obj_ptr;
  uVar1 = v_lam_obj_ptr + 0x177;
  if ((*(char *)((uint3)(uVar1 & 0x3fff) + 0x70000) != '\0') && ((v_obd_mon_inhibit & 2) != 0)) {
    if ((v_mon_flags_1 & 0x80) == 0) {
      *(undefined2 *)((uint3)(v_lam_obj_ptr + 0x130U & 0x3fff) + 0x70000) =
           *(undefined2 *)((uint3)(v_lam_obj_ptr + 0x48U & 0x3fff) + 0x70000);
    }
    else {
      *(undefined2 *)((uint3)(v_lam_obj_ptr + 0x130U & 0x3fff) + 0x70000) =
           *(undefined2 *)((uint3)(v_lam_obj_ptr + 0x12eU & 0x3fff) + 0x70000);
    }
    *(undefined2 *)((uint3)(sVar4 + 0x12eU & 0x3fff) + 0x70000) =
         *(undefined2 *)((uint3)(sVar4 + 0x48U & 0x3fff) + 0x70000);
    lib_axis_set_a_u8(0xb65,0x1c,v_rpm32);
    lib_axis_set_b_u16((short)&ax_lam_cat_osc_diag_71120,0x1c,v_air_charge_pred);
    if ((*(ushort *)((uint3)(sVar4 + 0x68U & 0x3fff) + 0x70000) & 4) == 0) {
      if (((*(short *)((uint3)(sVar4 + 0x2cU & 0x3fff) + 0x70000) == 0) &&
          (*(short *)((uint3)(sVar4 + 0x2eU & 0x3fff) + 0x70000) != 0)) &&
         (*(short *)((uint3)(sVar4 + 0x130U & 0x3fff) + 0x70000) < 0)) {
        sVar9 = lib_split2d_u16((short)&m_cat_osc_lean_ref,0x1c);
        uVar10 = lib_add_u16_s16_sat_s16
                           (*(undefined2 *)((uint3)(sVar4 + 0x2aU & 0x3fff) + 0x70000),
                            *(undefined2 *)(sVar4 + 0x130U));
        sVar8 = lib_mul_s16_u8_shr8(uVar10,c_cat_osc_dly_scale_k);
        uVar5 = lib_add_u8_s8_sat_u8
                          (*(undefined1 *)((uint3)(sVar4 + 0x6dU & 0x3fff) + 0x70000),sVar8 >> 9);
        uVar5 = lib_div_shl8_sat_u8(uVar5,sVar9 << 2);
        *(undefined1 *)((uint3)(sVar4 + 0x124U & 0x3fff) + 0x70000) = uVar5;
      }
      else {
        sVar9 = lib_split2d_u16((short)&m_cat_osc_lean_ref,0x1c);
        uVar5 = lib_div_shl8_sat_u8(*(undefined1 *)((uint3)(sVar4 + 0x6dU & 0x3fff) + 0x70000),
                                    sVar9 << 2);
        *(undefined1 *)((uint3)(sVar4 + 0x124U & 0x3fff) + 0x70000) = uVar5;
      }
    }
    else {
      unaff_r8 = lib_split2d_u16((short)&m_cat_osc_rich_ref,0x1c);
      if (*(short *)((uint3)(sVar4 + 0x2cU & 0x3fff) + 0x70000) == 0) {
        uVar7 = lib_mul_u16_u8_shr8(*(undefined2 *)((uint3)(sVar4 + 0x2aU & 0x3fff) + 0x70000),
                                    c_cat_osc_dly_scale_k);
        uVar5 = lib_add_sat_u8(*(undefined1 *)((uint3)(sVar4 + 0x6cU & 0x3fff) + 0x70000),uVar7 >> 9
                              );
        uVar5 = lib_div_shl8_sat_u8(uVar5,unaff_r8 << 2);
        *(undefined1 *)((uint3)(sVar4 + 0x125U & 0x3fff) + 0x70000) = uVar5;
      }
      else {
        lib_mul_s16_u8_shr8(*(undefined2 *)((uint3)(sVar4 + 0x130U & 0x3fff) + 0x70000),
                            c_cat_osc_dly_scale_k);
        uVar5 = lib_add_u8_s8_sat_u8
                          (*(undefined1 *)((uint3)(sVar4 + 0x6cU & 0x3fff) + 0x70000),
                           (short)(char)-(extraout_RH4 >> 1));
        uVar5 = lib_div_shl8_sat_u8(uVar5,unaff_r8 << 2);
        *(undefined1 *)((uint3)(sVar4 + 0x125U & 0x3fff) + 0x70000) = uVar5;
      }
    }
    if (*(char *)((uint3)(uVar1 & 0x3fff) + 0x70000) == '\x04') {
      uVar1 = sVar4 + 0x122;
      *(short *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
           *(short *)((uint3)(uVar1 & 0x3fff) + 0x70000) + 1;
      uVar10 = lib_add_sat_u16(*(undefined2 *)((uint3)(sVar4 + 0x128U & 0x3fff) + 0x70000),
                               *(undefined1 *)((uint3)(sVar4 + 0x125U & 0x3fff) + 0x70000));
      *(undefined2 *)((uint3)(sVar4 + 0x128U & 0x3fff) + 0x70000) = uVar10;
      uVar10 = lib_add_sat_u16(*(undefined2 *)((uint3)(sVar4 + 0x14cU & 0x3fff) + 0x70000),
                               *(undefined1 *)((uint3)(sVar4 + 0x6cU & 0x3fff) + 0x70000));
      *(undefined2 *)((uint3)(sVar4 + 0x14cU & 0x3fff) + 0x70000) = uVar10;
      uVar10 = lib_add_sat_u16(*(undefined2 *)((uint3)(sVar4 + 0x14eU & 0x3fff) + 0x70000),unaff_r8)
      ;
      *(undefined2 *)((uint3)(sVar4 + 0x14eU & 0x3fff) + 0x70000) = uVar10;
      uVar10 = lib_add_sat_u16(*(undefined2 *)((uint3)(sVar4 + 0x126U & 0x3fff) + 0x70000),
                               *(undefined1 *)((uint3)(sVar4 + 0x124U & 0x3fff) + 0x70000));
      *(undefined2 *)((uint3)(sVar4 + 0x126U & 0x3fff) + 0x70000) = uVar10;
      if (((*(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) & 3) == 0) ||
         (c_cat_osc_cnt_min < *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000))) {
        uVar7 = *(ushort *)((uint3)(sVar4 + 0x126U & 0x3fff) + 0x70000);
        lib_div_u32_u16_rnd_sat
                  (uVar7 << 8,uVar7 >> 8,*(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0x70000));
        uVar2 = sVar4 + 0x12a;
        *(undefined1 *)((uint3)(uVar2 & 0x3fff) + 0x70000) = extraout_RH4_00;
        uVar7 = *(ushort *)((uint3)(sVar4 + 0x128U & 0x3fff) + 0x70000);
        lib_div_u32_u16_rnd_sat
                  (uVar7 << 8,uVar7 >> 8,*(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0x70000));
        pbVar3 = (byte *)(sVar4 + 299);
        *(undefined1 *)((uint3)((ushort)pbVar3 & 0x3fff) + 0x70000) = extraout_RH4_01;
        if (*(byte *)((uint3)(uVar2 & 0x3fff) + 0x70000) < *pbVar3) {
          *(undefined1 *)((uint3)(sVar4 + 300U & 0x3fff) + 0x70000) =
               *(undefined1 *)((uint3)((ushort)pbVar3 & 0x3fff) + 0x70000);
        }
        else {
          *(undefined1 *)((uint3)(sVar4 + 300U & 0x3fff) + 0x70000) =
               *(undefined1 *)((uint3)(uVar2 & 0x3fff) + 0x70000);
        }
      }
    }
    uVar1 = sVar4 + 0x122;
    if (c_cat_osc_cnt_min < *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000)) {
      cVar6 = lib_sub_u8_sat_s8(*(undefined1 *)((uint3)(sVar4 + 0x12aU & 0x3fff) + 0x70000),
                                *(undefined1 *)((uint3)(sVar4 + 299U & 0x3fff) + 0x70000));
      if (((c_cat_osc_thr1 <= *(byte *)((uint3)(sVar4 + 299U & 0x3fff) + 0x70000)) ||
          (c_cat_osc_thr2 <= *(byte *)((uint3)(sVar4 + 0x12aU & 0x3fff) + 0x70000))) ||
         ((c_cat_osc_diff_hi <= cVar6 || (cVar6 <= c_cat_osc_diff_lo)))) {
        v_mon_flags_1 = v_mon_flags_1 | 0x40;
      }
      DAT_00fdbc = DAT_00fdbc | 1;
      v_mon_flags_1 = v_mon_flags_1 | 0x200;
      lam_o2_up_inact_rep();
      uVar10 = lib_div_u32_u16_rnd_sat
                         (*(undefined2 *)((uint3)(sVar4 + 0x14cU & 0x3fff) + 0x70000),0,
                          *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0x70000));
      *(undefined2 *)((uint3)(sVar4 + 0x158U & 0x3fff) + 0x70000) = uVar10;
      uVar10 = lib_div_u32_u16_rnd_sat
                         (*(undefined2 *)((uint3)(sVar4 + 0x14eU & 0x3fff) + 0x70000),0,
                          *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0x70000));
      *(undefined2 *)((uint3)(sVar4 + 0x15aU & 0x3fff) + 0x70000) = uVar10;
    }
  }
  return;
}


/* ---- disassembly ----
0ca42e  mov [-r0],r9
0ca430  mov [-r0],r8
0ca432  mov [-r0],r6
0ca434  mov r9,0xf5ec
0ca438  mov r6,r9
0ca43a  add r6,#0x177
0ca43e  movb RL1,[r6]
0ca440  jmpa cc_EQ,0x0ca6ac
0ca444  jb 0xfd44.0x1,0x0ca44c
0ca448  jmpa cc_UC,0x0ca6ac
0ca44c  LAB_0ca44c: jnb 0xfd62.0x7,0x0ca45a
0ca450  mov r12,[r9+#0x12e]
0ca454  mov [r9+#0x130],r12
0ca458  jmpr cc_UC,0x0ca462
0ca45a  LAB_0ca45a: mov r12,[r9+#0x48]
0ca45e  mov [r9+#0x130],r12
0ca462  LAB_0ca462: mov r12,[r9+#0x48]
0ca466  mov [r9+#0x12e],r12
0ca46a  mov r12,#0xb65
0ca46e  mov r13,#0x1c
0ca472  movbz r14,0xcada
0ca476  calls 0x0a3002
0ca47a  mov r12,#0x1120
0ca47e  mov r13,#0x1c
0ca482  mov r14,0xd6de
0ca486  calls 0x0a310a
0ca48a  mov r12,[r9+#0x68]
0ca48e  jnb r12.0x2,0x0ca502
0ca492  mov r12,#0x1dbc
0ca496  mov r13,#0x1c
0ca49a  calls 0x0a3296
0ca49e  mov r8,r4
0ca4a0  mov r12,[r9+#0x2c]
0ca4a4  cmp r12,#0x0
0ca4a6  jmpr cc_ULE,0x0ca4d6
0ca4a8  mov r12,[r9+#0x130]
0ca4ac  movbz r13,0x191
0ca4b0  calls 0x0a4970
0ca4b4  ashr r4,#0x9
0ca4b6  negb RL4
0ca4b8  movbs r13,RL4
0ca4ba  movb RL1,[r9+#0x6c]
0ca4be  movbz r12,RL1
0ca4c0  calls 0x0a42b0
0ca4c4  movbz r12,RL4
0ca4c6  mov r13,r8
0ca4c8  shl r13,#0x2
0ca4ca  calls 0x0a44e6
0ca4ce  movb [r9+#0x125],RL4
0ca4d2  jmpa cc_UC,0x0ca582
0ca4d6  LAB_0ca4d6: mov r12,[r9+#0x2a]
0ca4da  movbz r13,0x191
0ca4de  calls 0x0a4b1a
0ca4e2  mov r13,r4
0ca4e4  shr r13,#0x9
0ca4e6  movb RL1,[r9+#0x6c]
0ca4ea  movbz r12,RL1
0ca4ec  calls 0x0a42ce
0ca4f0  movbz r12,RL4
0ca4f2  mov r13,r8
0ca4f4  shl r13,#0x2
0ca4f6  calls 0x0a44e6
0ca4fa  movb [r9+#0x125],RL4
0ca4fe  jmpa cc_UC,0x0ca582
0ca502  LAB_0ca502: mov r12,[r9+#0x2c]
0ca506  jmpr cc_NE,0x0ca564
0ca508  mov r12,[r9+#0x2e]
0ca50c  cmp r12,#0x0
0ca50e  jmpr cc_ULE,0x0ca564
0ca510  mov r12,r9
0ca512  add r12,#0x130
0ca516  mov r13,[r12]
0ca518  cmp r13,#0x0
0ca51a  jmpr cc_SGE,0x0ca564
0ca51c  mov [-r0],r12
0ca51e  mov r12,#0x1d74
0ca522  mov r13,#0x1c
0ca526  calls 0x0a3296
0ca52a  shl r4,#0x2
0ca52c  mov [-r0],r4
0ca52e  mov r12,[r9+#0x2a]
0ca532  mov r13,[r0+#0x2]
0ca536  mov r13,[r13]
0ca538  calls 0x0a4280
0ca53c  mov r12,r4
0ca53e  movbz r13,0x191
0ca542  calls 0x0a4970
0ca546  mov r13,r4
0ca548  ashr r13,#0x9
0ca54a  movb RL1,[r9+#0x6d]
0ca54e  movbz r12,RL1
0ca550  calls 0x0a42b0
0ca554  movbz r12,RL4
0ca556  mov r13,[r0+]
0ca558  add r0,#0x2
0ca55a  calls 0x0a44e6
0ca55e  movb [r9+#0x124],RL4
0ca562  jmpr cc_UC,0x0ca582
0ca564  LAB_0ca564: mov r12,#0x1d74
0ca568  mov r13,#0x1c
0ca56c  calls 0x0a3296
0ca570  mov r13,r4
0ca572  shl r13,#0x2
0ca574  movb RL1,[r9+#0x6d]
0ca578  movbz r12,RL1
0ca57a  calls 0x0a44e6
0ca57e  movb [r9+#0x124],RL4
0ca582  LAB_0ca582: movb RL6,[r6]
0ca584  cmpb RL6,#0x4
0ca586  jmpa cc_NE,0x0ca63e
0ca58a  mov r6,r9
0ca58c  add r6,#0x122
0ca590  mov r12,[r6]
0ca592  add r12,#0x1
0ca594  mov [r6],r12
0ca596  mov r12,[r9+#0x128]
0ca59a  movb RL1,[r9+#0x125]
0ca59e  movbz r13,RL1
0ca5a0  calls 0x0a42e6
0ca5a4  mov [r9+#0x128],r4
0ca5a8  mov r12,[r9+#0x14c]
0ca5ac  movb RL1,[r9+#0x6c]
0ca5b0  movbz r13,RL1
0ca5b2  calls 0x0a42e6
0ca5b6  mov [r9+#0x14c],r4
0ca5ba  mov r12,[r9+#0x14e]
0ca5be  mov r13,r8
0ca5c0  calls 0x0a42e6
0ca5c4  mov [r9+#0x14e],r4
0ca5c8  mov r12,[r9+#0x126]
0ca5cc  movb RL1,[r9+#0x124]
0ca5d0  movbz r13,RL1
0ca5d2  calls 0x0a42e6
0ca5d6  mov [r9+#0x126],r4
0ca5da  mov r8,[r6]
0ca5dc  and r8,#0x3
0ca5de  jmpr cc_EQ,0x0ca5e8
0ca5e0  mov r8,[r6]
0ca5e2  cmp r8,0x6dc
0ca5e6  jmpr cc_ULE,0x0ca63e
0ca5e8  LAB_0ca5e8: mov r8,[r9+#0x126]
0ca5ec  mov r13,#0x0
0ca5ee  mov r12,r8
0ca5f0  shl r12,#0x8
0ca5f2  shl r13,#0x8
0ca5f4  shr r8,#0x8
0ca5f6  or r13,r8
0ca5f8  mov r14,[r6]
0ca5fa  calls 0x0a4528
0ca5fe  shr r4,#0x8
0ca600  mov r8,r9
0ca602  add r8,#0x12a
0ca606  movb [r8],RL4
0ca608  mov r12,[r9+#0x128]
0ca60c  mov r13,#0x0
0ca60e  mov r14,r12
0ca610  shl r12,#0x8
0ca612  shl r13,#0x8
0ca614  shr r14,#0x8
0ca616  or r13,r14
0ca618  mov r14,[r6]
0ca61a  calls 0x0a4528
0ca61e  shr r4,#0x8
0ca620  mov r12,r9
0ca622  add r12,#0x12b
0ca626  movb [r12],RL4
0ca628  movb RL6,[r8]
0ca62a  mov r1,r12
0ca62c  cmpb RL6,[r1]
0ca62e  jmpr cc_NC,0x0ca638
0ca630  movb RL6,[r12]
0ca632  movb [r9+#0x12c],RL6
0ca636  jmpr cc_UC,0x0ca63e
0ca638  LAB_0ca638: movb RL6,[r8]
0ca63a  movb [r9+#0x12c],RL6
0ca63e  LAB_0ca63e: mov r8,r9
0ca640  add r8,#0x122
0ca644  mov r6,[r8]
0ca646  cmp r6,0x6dc
0ca64a  jmpr cc_ULE,0x0ca6ac
0ca64c  movb RL1,[r9+#0x12a]
0ca650  movbz r12,RL1
0ca652  movb RL1,[r9+#0x12b]
0ca656  movbz r13,RL1
0ca658  calls 0x0a4e06
0ca65c  movb RL6,RL4
0ca65e  movb RL1,[r9+#0x12b]
0ca662  cmpb RL1,0x427
0ca666  jmpr cc_NC,0x0ca67e
0ca668  movb RL1,[r9+#0x12a]
0ca66c  cmpb RL1,0x426
0ca670  jmpr cc_NC,0x0ca67e
0ca672  cmpb RL6,0x9f6
0ca676  jmpr cc_SGE,0x0ca67e
0ca678  cmpb RL6,0x9f7
0ca67c  jmpr cc_SGT,0x0ca680
0ca67e  LAB_0ca67e: bset 0xfd62.0x6
0ca680  LAB_0ca680: bset 0xfdbc.0x0
0ca682  bset 0xfd62.0x9
0ca684  calls 0x0c391c
0ca688  mov r6,[r9+#0x14c]
0ca68c  mov r12,r6
0ca68e  mov r13,#0x0
0ca690  mov r14,[r8]
0ca692  calls 0x0a4528
0ca696  mov [r9+#0x158],r4
0ca69a  mov r6,[r9+#0x14e]
0ca69e  mov r12,r6
0ca6a0  mov r13,#0x0
0ca6a2  mov r14,[r8]
0ca6a4  calls 0x0a4528
0ca6a8  mov [r9+#0x15a],r4
0ca6ac  LAB_0ca6ac: mov r6,[r0+]
0ca6ae  mov r8,[r0+]
0ca6b0  mov r9,[r0+]
0ca6b2  rets
*/
