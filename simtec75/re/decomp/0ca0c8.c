// lam_o2_switch_diag @ 0ca0c8  (870 bytes)

/* called by lam_cat_mon_sm: front O2 switching period monitor (+0x11E SM), calls lam_o2_up_slow_rep
   (P0134 id 0x6B) */

void lam_o2_switch_diag(void)

{
  ushort uVar1;
  ushort uVar2;
  undefined2 *puVar3;
  ushort uVar4;
  short sVar5;
  byte bVar6;
  char cVar7;
  byte extraout_RH4;
  ushort uVar8;
  byte extraout_RH4_00;
  undefined1 extraout_RH4_01;
  undefined1 extraout_RH4_02;
  undefined2 uVar9;
  
  sVar5 = v_lam_obj_ptr;
  if ((*(char *)((uint3)(v_lam_obj_ptr + 0x177U & 0x3fff) + 0x70000) == '\0') ||
     ((v_obd_mon_inhibit & 2) == 0)) {
    *(undefined1 *)((uint3)(v_lam_obj_ptr + 0x11eU & 0x3fff) + 0x70000) = 0;
    *(undefined2 *)((uint3)(sVar5 + 0x136U & 0x3fff) + 0x70000) = 0;
    return;
  }
  uVar2 = v_lam_obj_ptr + 0x11e;
  cVar7 = *(char *)((uint3)(uVar2 & 0x3fff) + 0x70000);
  if (cVar7 == '\x02') {
    puVar3 = (undefined2 *)(v_lam_obj_ptr + 0x6a);
    if (*(ushort *)((uint3)((ushort)puVar3 & 0x3fff) + 0x70000) <=
        *(ushort *)((uint3)(v_lam_obj_ptr + 0x132U & 0x3fff) + 0x70000)) {
      uVar8 = v_lam_obj_ptr + 0x138;
      if (*(ushort *)((uint3)(uVar8 & 0x3fff) + 0x70000) <= c_o2_sw_cnt_min) {
        if (*(ushort *)((uint3)((ushort)puVar3 & 0x3fff) + 0x70000) <
            *(ushort *)((uint3)(v_lam_obj_ptr + 0x134U & 0x3fff) + 0x70000)) {
          lib_axis_set_a_u16((short)&ax_lam_o2_switch_diag_7112e,0x1c,v_air_flow_ref);
          bVar6 = lib_split1d_u8((short)&m_o2_sw_ref_rich_lean,0x1c);
          *(short *)((uint3)(uVar8 & 0x3fff) + 0x70000) =
               *(short *)((uint3)(uVar8 & 0x3fff) + 0x70000) + 1;
          uVar9 = lib_add_sat_u16(*(undefined2 *)((uint3)(sVar5 + 0x144U & 0x3fff) + 0x70000),
                                  *(undefined2 *)((uint3)(sVar5 + 0x136U & 0x3fff) + 0x70000));
          *(undefined2 *)((uint3)(sVar5 + 0x144U & 0x3fff) + 0x70000) = uVar9;
          uVar9 = lib_add_sat_u16(*(undefined2 *)((uint3)(sVar5 + 0x146U & 0x3fff) + 0x70000),bVar6)
          ;
          *(undefined2 *)((uint3)(sVar5 + 0x146U & 0x3fff) + 0x70000) = uVar9;
          lib_div_shl16_rnd_sat
                    (*(undefined2 *)((uint3)(sVar5 + 0x136U & 0x3fff) + 0x70000),(ushort)bVar6 << 1)
          ;
          *(byte *)((uint3)(sVar5 + 0x13cU & 0x3fff) + 0x70000) = extraout_RH4 >> 1;
          uVar9 = lib_add_sat_u16(*(undefined2 *)((uint3)(sVar5 + 0x13eU & 0x3fff) + 0x70000),
                                  *(undefined1 *)((uint3)(sVar5 + 0x13cU & 0x3fff) + 0x70000));
          *(undefined2 *)((uint3)(sVar5 + 0x13eU & 0x3fff) + 0x70000) = uVar9;
          goto LAB_0ca288;
        }
        uVar8 = lib_sub_sat_u16(*puVar3,c_o2_sw_mono_hyst);
        if (uVar8 < *(ushort *)((uint3)(sVar5 + 0x120U & 0x3fff) + 0x70000)) {
LAB_0ca25e:
          *(short *)((uint3)(sVar5 + 0x136U & 0x3fff) + 0x70000) =
               *(short *)((uint3)(sVar5 + 0x136U & 0x3fff) + 0x70000) + 1;
          goto LAB_0ca29c;
        }
      }
      goto LAB_0ca26c;
    }
  }
  else {
    if (cVar7 != '\x01') {
      if (*(ushort *)((uint3)(v_lam_obj_ptr + 0x6aU & 0x3fff) + 0x70000) <
          *(ushort *)((uint3)(v_lam_obj_ptr + 0x134U & 0x3fff) + 0x70000)) {
LAB_0ca288:
        *(undefined1 *)((uint3)(uVar2 & 0x3fff) + 0x70000) = 1;
        goto LAB_0ca29c;
      }
      if (*(ushort *)((uint3)(v_lam_obj_ptr + 0x6aU & 0x3fff) + 0x70000) <=
          *(ushort *)((uint3)(v_lam_obj_ptr + 0x132U & 0x3fff) + 0x70000)) goto LAB_0ca29c;
LAB_0ca298:
      *(undefined1 *)((uint3)(uVar2 & 0x3fff) + 0x70000) = 2;
      goto LAB_0ca29c;
    }
    puVar3 = (undefined2 *)(v_lam_obj_ptr + 0x6a);
    if (*(ushort *)((uint3)(v_lam_obj_ptr + 0x134U & 0x3fff) + 0x70000) <=
        *(ushort *)((uint3)((ushort)puVar3 & 0x3fff) + 0x70000)) {
      uVar8 = v_lam_obj_ptr + 0x13a;
      if (*(ushort *)((uint3)(uVar8 & 0x3fff) + 0x70000) <= c_o2_sw_cnt_min) {
        if (*(ushort *)((uint3)(v_lam_obj_ptr + 0x132U & 0x3fff) + 0x70000) <
            *(ushort *)((uint3)((ushort)puVar3 & 0x3fff) + 0x70000)) {
          lib_axis_set_a_u16((short)&ax_lam_o2_switch_diag_7112e,0x1c,v_air_flow_ref);
          bVar6 = lib_split1d_u8((short)&m_o2_sw_ref_lean_rich,0x1c);
          *(short *)((uint3)(uVar8 & 0x3fff) + 0x70000) =
               *(short *)((uint3)(uVar8 & 0x3fff) + 0x70000) + 1;
          uVar9 = lib_add_sat_u16(*(undefined2 *)((uint3)(sVar5 + 0x148U & 0x3fff) + 0x70000),
                                  *(undefined2 *)((uint3)(sVar5 + 0x136U & 0x3fff) + 0x70000));
          *(undefined2 *)((uint3)(sVar5 + 0x148U & 0x3fff) + 0x70000) = uVar9;
          uVar9 = lib_add_sat_u16(*(undefined2 *)((uint3)(sVar5 + 0x14aU & 0x3fff) + 0x70000),bVar6)
          ;
          *(undefined2 *)((uint3)(sVar5 + 0x14aU & 0x3fff) + 0x70000) = uVar9;
          lib_div_shl16_rnd_sat
                    (*(undefined2 *)((uint3)(sVar5 + 0x136U & 0x3fff) + 0x70000),(ushort)bVar6 << 1)
          ;
          *(byte *)((uint3)(sVar5 + 0x13dU & 0x3fff) + 0x70000) = extraout_RH4_00 >> 1;
          uVar9 = lib_add_sat_u16(*(undefined2 *)((uint3)(sVar5 + 0x140U & 0x3fff) + 0x70000),
                                  *(undefined1 *)((uint3)(sVar5 + 0x13dU & 0x3fff) + 0x70000));
          *(undefined2 *)((uint3)(sVar5 + 0x140U & 0x3fff) + 0x70000) = uVar9;
          goto LAB_0ca298;
        }
        uVar8 = lib_add_sat_u16(*puVar3,c_o2_sw_mono_hyst);
        if (*(ushort *)((uint3)(sVar5 + 0x120U & 0x3fff) + 0x70000) < uVar8) goto LAB_0ca25e;
      }
LAB_0ca26c:
      *(undefined2 *)((uint3)(sVar5 + 0x136U & 0x3fff) + 0x70000) = 0;
      *(undefined1 *)((uint3)(uVar2 & 0x3fff) + 0x70000) = 0;
      goto LAB_0ca29c;
    }
  }
  *(undefined2 *)((uint3)(v_lam_obj_ptr + 0x136U & 0x3fff) + 0x70000) = 0;
LAB_0ca29c:
  *(undefined2 *)((uint3)(sVar5 + 0x120U & 0x3fff) + 0x70000) =
       *(undefined2 *)((uint3)(sVar5 + 0x6aU & 0x3fff) + 0x70000);
  uVar2 = sVar5 + 0x138;
  if ((c_o2_sw_cnt_min < *(ushort *)((uint3)(uVar2 & 0x3fff) + 0x70000)) &&
     (uVar8 = sVar5 + 0x13a, c_o2_sw_cnt_min < *(ushort *)((uint3)(uVar8 & 0x3fff) + 0x70000))) {
    uVar1 = *(ushort *)((uint3)(sVar5 + 0x140U & 0x3fff) + 0x70000);
    lib_div_u32_u16_rnd_sat
              (uVar1 << 8,uVar1 >> 8,*(undefined2 *)((uint3)(uVar8 & 0x3fff) + 0x70000));
    uVar4 = sVar5 + 0x143;
    *(undefined1 *)((uint3)(uVar4 & 0x3fff) + 0x70000) = extraout_RH4_01;
    uVar1 = *(ushort *)((uint3)(sVar5 + 0x13eU & 0x3fff) + 0x70000);
    lib_div_u32_u16_rnd_sat
              (uVar1 << 8,uVar1 >> 8,*(undefined2 *)((uint3)(uVar2 & 0x3fff) + 0x70000));
    uVar1 = sVar5 + 0x142;
    *(undefined1 *)((uint3)(uVar1 & 0x3fff) + 0x70000) = extraout_RH4_02;
    cVar7 = lib_sub_u8_sat_s8(*(undefined1 *)((uint3)(uVar1 & 0x3fff) + 0x70000),
                              *(undefined1 *)((uint3)(uVar4 & 0x3fff) + 0x70000));
    if ((c_o2_sw_thr1 <= *(byte *)((uint3)(uVar4 & 0x3fff) + 0x70000)) ||
       (((c_o2_sw_thr2 <= *(byte *)((uint3)(uVar1 & 0x3fff) + 0x70000) || (cVar7 <= c_o2_sw_diff_lo)
         ) || (c_o2_sw_diff_hi <= cVar7)))) {
      v_mon_flags_1 = v_mon_flags_1 | 0x100;
    }
    DAT_00fdbc = DAT_00fdbc | 2;
    v_mon_flags_1 = v_mon_flags_1 | 0x200;
    lam_o2_up_slow_rep();
    *(undefined2 *)((uint3)(sVar5 + 0x150U & 0x3fff) + 0x70000) =
         *(undefined2 *)((uint3)(sVar5 + 0x134U & 0x3fff) + 0x70000);
    *(undefined2 *)((uint3)(sVar5 + 0x152U & 0x3fff) + 0x70000) =
         *(undefined2 *)((uint3)(sVar5 + 0x132U & 0x3fff) + 0x70000);
    uVar9 = lib_div_u32_u16_rnd_sat
                      (*(undefined2 *)((uint3)(sVar5 + 0x144U & 0x3fff) + 0x70000),0,
                       *(undefined2 *)((uint3)(uVar8 & 0x3fff) + 0x70000));
    *(undefined2 *)((uint3)(sVar5 + 0x144U & 0x3fff) + 0x70000) = uVar9;
    uVar9 = lib_div_u32_u16_rnd_sat
                      (*(undefined2 *)((uint3)(sVar5 + 0x146U & 0x3fff) + 0x70000),0,
                       *(undefined2 *)((uint3)(uVar8 & 0x3fff) + 0x70000));
    *(undefined2 *)((uint3)(sVar5 + 0x146U & 0x3fff) + 0x70000) = uVar9;
    if (*(ushort *)((uint3)(sVar5 + 0x144U & 0x3fff) + 0x70000) < 0x67) {
      *(char *)((uint3)(sVar5 + 0x154U & 0x3fff) + 0x70000) =
           (char)*(undefined2 *)((uint3)(sVar5 + 0x144U & 0x3fff) + 0x70000);
    }
    else {
      *(undefined1 *)((uint3)(sVar5 + 0x154U & 0x3fff) + 0x70000) = 0x66;
    }
    if (*(ushort *)((uint3)(sVar5 + 0x146U & 0x3fff) + 0x70000) < 0x67) {
      *(char *)((uint3)(sVar5 + 0x155U & 0x3fff) + 0x70000) =
           (char)*(undefined2 *)((uint3)(sVar5 + 0x146U & 0x3fff) + 0x70000);
    }
    else {
      *(undefined1 *)((uint3)(sVar5 + 0x155U & 0x3fff) + 0x70000) = 0x66;
    }
    uVar9 = lib_div_u32_u16_rnd_sat
                      (*(undefined2 *)((uint3)(sVar5 + 0x148U & 0x3fff) + 0x70000),0,
                       *(undefined2 *)((uint3)(uVar2 & 0x3fff) + 0x70000));
    *(undefined2 *)((uint3)(sVar5 + 0x148U & 0x3fff) + 0x70000) = uVar9;
    uVar9 = lib_div_u32_u16_rnd_sat
                      (*(undefined2 *)((uint3)(sVar5 + 0x14aU & 0x3fff) + 0x70000),0,
                       *(undefined2 *)((uint3)(uVar2 & 0x3fff) + 0x70000));
    *(undefined2 *)((uint3)(sVar5 + 0x14aU & 0x3fff) + 0x70000) = uVar9;
    if (*(ushort *)((uint3)(sVar5 + 0x148U & 0x3fff) + 0x70000) < 0x67) {
      *(char *)((uint3)(sVar5 + 0x156U & 0x3fff) + 0x70000) =
           (char)*(undefined2 *)((uint3)(sVar5 + 0x148U & 0x3fff) + 0x70000);
    }
    else {
      *(undefined1 *)((uint3)(sVar5 + 0x156U & 0x3fff) + 0x70000) = 0x66;
    }
    if (*(ushort *)((uint3)(sVar5 + 0x14aU & 0x3fff) + 0x70000) < 0x67) {
      *(char *)((uint3)(sVar5 + 0x157U & 0x3fff) + 0x70000) =
           (char)*(undefined2 *)((uint3)(sVar5 + 0x14aU & 0x3fff) + 0x70000);
    }
    else {
      *(undefined1 *)((uint3)(sVar5 + 0x157U & 0x3fff) + 0x70000) = 0x66;
    }
  }
  return;
}


/* ---- disassembly ----
0ca0c8  mov [-r0],r9
0ca0ca  mov [-r0],r8
0ca0cc  mov [-r0],r7
0ca0ce  mov [-r0],r6
0ca0d0  mov r8,0xf5ec
0ca0d4  movb RL1,[r8+#0x177]
0ca0d8  jmpa cc_EQ,0x0ca418
0ca0dc  jb 0xfd44.0x1,0x0ca0e4
0ca0e0  jmpa cc_UC,0x0ca418
0ca0e4  LAB_0ca0e4: mov r9,r8
0ca0e6  add r9,#0x11e
0ca0ea  movb RL1,[r9]
0ca0ec  cmpb RL1,#0x2
0ca0ee  jmpr cc_EQ,0x0ca0fa
0ca0f0  cmpb RL1,#0x1
0ca0f2  jmpa cc_EQ,0x0ca1ac
0ca0f6  jmpa cc_UC,0x0ca278
0ca0fa  LAB_0ca0fa: mov r12,r8
0ca0fc  add r12,#0x6a
0ca100  mov r6,[r12]
0ca102  mov r7,[r8+#0x132]
0ca106  cmp r6,r7
0ca108  jmpa cc_UGT,0x0ca1bc
0ca10c  mov r7,r8
0ca10e  add r7,#0x138
0ca112  mov r6,[r7]
0ca114  cmp r6,0x6e0
0ca118  jmpa cc_UGT,0x0ca26c
0ca11c  mov r6,[r12]
0ca11e  mov r13,[r8+#0x134]
0ca122  cmp r6,r13
0ca124  jmpr cc_NC,0x0ca194
0ca126  mov r12,#0x112e
0ca12a  mov r13,#0x1c
0ca12e  mov r14,0xd6e4
0ca132  calls 0x0a30b6
0ca136  mov r12,#0x33b5
0ca13a  mov r13,#0x1c
0ca13e  calls 0x0a3168
0ca142  movb RL6,RL4
0ca144  mov r12,[r7]
0ca146  add r12,#0x1
0ca148  mov [r7],r12
0ca14a  mov r12,[r8+#0x144]
0ca14e  mov r13,[r8+#0x136]
0ca152  calls 0x0a42e6
0ca156  mov [r8+#0x144],r4
0ca15a  mov r12,[r8+#0x146]
0ca15e  movbz r13,RL6
0ca160  calls 0x0a42e6
0ca164  mov [r8+#0x146],r4
0ca168  mov r12,[r8+#0x136]
0ca16c  movbz r13,RL6
0ca16e  shl r13,#0x1
0ca170  calls 0x0a4504
0ca174  shr r4,#0x9
0ca176  mov r12,r8
0ca178  add r12,#0x13c
0ca17c  movb [r12],RL4
0ca17e  mov r6,r12
0ca180  mov r12,[r8+#0x13e]
0ca184  movb RL6,[r6]
0ca186  movbz r13,RL6
0ca188  calls 0x0a42e6
0ca18c  mov [r8+#0x13e],r4
0ca190  jmpa cc_UC,0x0ca288
0ca194  LAB_0ca194: mov r12,[r12]
0ca196  mov r13,0x86e
0ca19a  calls 0x0a4eb2
0ca19e  mov r6,[r8+#0x120]
0ca1a2  cmp r4,r6
0ca1a4  jmpa cc_NC,0x0ca26c
0ca1a8  jmpa cc_UC,0x0ca25e
0ca1ac  LAB_0ca1ac: mov r12,r8
0ca1ae  add r12,#0x6a
0ca1b2  mov r6,[r12]
0ca1b4  mov r7,[r8+#0x134]
0ca1b8  cmp r6,r7
0ca1ba  jmpr cc_NC,0x0ca1c6
0ca1bc  LAB_0ca1bc: mov r9,#0x0
0ca1be  mov [r8+#0x136],r9
0ca1c2  jmpa cc_UC,0x0ca29c
0ca1c6  LAB_0ca1c6: mov r7,r8
0ca1c8  add r7,#0x13a
0ca1cc  mov r6,[r7]
0ca1ce  cmp r6,0x6e0
0ca1d2  jmpa cc_UGT,0x0ca26c
0ca1d6  mov r6,[r12]
0ca1d8  mov r13,[r8+#0x132]
0ca1dc  cmp r6,r13
0ca1de  jmpr cc_ULE,0x0ca24c
0ca1e0  mov r12,#0x112e
0ca1e4  mov r13,#0x1c
0ca1e8  mov r14,0xd6e4
0ca1ec  calls 0x0a30b6
0ca1f0  mov r12,#0x33bb
0ca1f4  mov r13,#0x1c
0ca1f8  calls 0x0a3168
0ca1fc  movb RL6,RL4
0ca1fe  mov r12,[r7]
0ca200  add r12,#0x1
0ca202  mov [r7],r12
0ca204  mov r12,[r8+#0x148]
0ca208  mov r13,[r8+#0x136]
0ca20c  calls 0x0a42e6
0ca210  mov [r8+#0x148],r4
0ca214  mov r12,[r8+#0x14a]
0ca218  movbz r13,RL6
0ca21a  calls 0x0a42e6
0ca21e  mov [r8+#0x14a],r4
0ca222  mov r12,[r8+#0x136]
0ca226  movbz r13,RL6
0ca228  shl r13,#0x1
0ca22a  calls 0x0a4504
0ca22e  shr r4,#0x9
0ca230  mov r12,r8
0ca232  add r12,#0x13d
0ca236  movb [r12],RL4
0ca238  mov r6,r12
0ca23a  mov r12,[r8+#0x140]
0ca23e  movb RL6,[r6]
0ca240  movbz r13,RL6
0ca242  calls 0x0a42e6
0ca246  mov [r8+#0x140],r4
0ca24a  jmpr cc_UC,0x0ca298
0ca24c  LAB_0ca24c: mov r12,[r12]
0ca24e  mov r13,0x86e
0ca252  calls 0x0a42e6
0ca256  mov r6,[r8+#0x120]
0ca25a  cmp r4,r6
0ca25c  jmpr cc_ULE,0x0ca26c
0ca25e  LAB_0ca25e: mov r9,r8
0ca260  add r9,#0x136
0ca264  mov r6,[r9]
0ca266  add r6,#0x1
0ca268  mov [r9],r6
0ca26a  jmpr cc_UC,0x0ca29c
0ca26c  LAB_0ca26c: mov r6,#0x0
0ca26e  mov [r8+#0x136],r6
0ca272  movb RL7,#0x0
0ca274  movb [r9],RL7
0ca276  jmpr cc_UC,0x0ca29c
0ca278  LAB_0ca278: mov r12,r8
0ca27a  add r12,#0x6a
0ca27e  mov r6,[r12]
0ca280  mov r7,[r8+#0x134]
0ca284  cmp r6,r7
0ca286  jmpr cc_NC,0x0ca28e
0ca288  LAB_0ca288: movb RL6,#0x1
0ca28a  movb [r9],RL6
0ca28c  jmpr cc_UC,0x0ca29c
0ca28e  LAB_0ca28e: mov r6,[r12]
0ca290  mov r7,[r8+#0x132]
0ca294  cmp r6,r7
0ca296  jmpr cc_ULE,0x0ca29c
0ca298  LAB_0ca298: movb RL6,#0x2
0ca29a  movb [r9],RL6
0ca29c  LAB_0ca29c: mov r9,[r8+#0x6a]
0ca2a0  mov [r8+#0x120],r9
0ca2a4  mov r9,r8
0ca2a6  add r9,#0x138
0ca2aa  mov r6,[r9]
0ca2ac  cmp r6,0x6e0
0ca2b0  jmpa cc_ULE,0x0ca424
0ca2b4  mov r7,r8
0ca2b6  add r7,#0x13a
0ca2ba  mov r6,[r7]
0ca2bc  cmp r6,0x6e0
0ca2c0  jmpa cc_ULE,0x0ca424
0ca2c4  mov r6,[r8+#0x140]
0ca2c8  mov r13,#0x0
0ca2ca  mov r12,r6
0ca2cc  shl r12,#0x8
0ca2ce  shl r13,#0x8
0ca2d0  shr r6,#0x8
0ca2d2  or r13,r6
0ca2d4  mov r14,[r7]
0ca2d6  calls 0x0a4528
0ca2da  shr r4,#0x8
0ca2dc  mov r12,r8
0ca2de  add r12,#0x143
0ca2e2  movb [r12],RL4
0ca2e4  mov r6,r12
0ca2e6  mov r12,[r8+#0x13e]
0ca2ea  mov r13,#0x0
0ca2ec  mov r14,r12
0ca2ee  shl r12,#0x8
0ca2f0  shl r13,#0x8
0ca2f2  shr r14,#0x8
0ca2f4  or r13,r14
0ca2f6  mov r14,[r9]
0ca2f8  calls 0x0a4528
0ca2fc  shr r4,#0x8
0ca2fe  mov r13,r8
0ca300  add r13,#0x142
0ca304  movb [r13],RL4
0ca306  mov r12,r6
0ca308  mov [-r0],r12
0ca30a  mov [-r0],r13
0ca30c  movb RL1,[r13]
0ca30e  movbz r12,RL1
0ca310  mov r14,[r0+#0x2]
0ca314  movb RL1,[r14]
0ca316  movbz r13,RL1
0ca318  calls 0x0a4e06
0ca31c  movb RL6,RL4
0ca31e  mov r13,[r0+]
0ca320  mov r12,[r0+]
0ca322  movb RL1,[r12]
0ca324  cmpb RL1,0x429
0ca328  jmpr cc_NC,0x0ca340
0ca32a  movb RL1,[r13]
0ca32c  cmpb RL1,0x428
0ca330  jmpr cc_NC,0x0ca340
0ca332  movb RL1,RL6
0ca334  cmpb RL1,0x9f9
0ca338  jmpr cc_SLE,0x0ca340
0ca33a  cmpb RL1,0x9f8
0ca33e  jmpr cc_SLT,0x0ca342
0ca340  LAB_0ca340: bset 0xfd62.0x8
0ca342  LAB_0ca342: bset 0xfdbc.0x1
0ca344  bset 0xfd62.0x9
0ca346  calls 0x0c393e
0ca34a  mov r6,[r8+#0x134]
0ca34e  mov [r8+#0x150],r6
0ca352  mov r6,[r8+#0x132]
0ca356  mov [r8+#0x152],r6
0ca35a  mov r6,[r8+#0x144]
0ca35e  mov r12,r6
0ca360  mov r13,#0x0
0ca362  mov r14,[r7]
0ca364  calls 0x0a4528
0ca368  mov [r8+#0x144],r4
0ca36c  mov r6,[r8+#0x146]
0ca370  mov r12,r6
0ca372  mov r13,#0x0
0ca374  mov r14,[r7]
0ca376  calls 0x0a4528
0ca37a  mov [r8+#0x146],r4
0ca37e  mov r6,[r8+#0x144]
0ca382  cmp r6,#0x66
0ca386  jmpr cc_ULE,0x0ca392
0ca388  movb RL6,#0x66
0ca38c  movb [r8+#0x154],RL6
0ca390  jmpr cc_UC,0x0ca39a
0ca392  LAB_0ca392: mov r6,[r8+#0x144]
0ca396  movb [r8+#0x154],RL6
0ca39a  LAB_0ca39a: mov r6,[r8+#0x146]
0ca39e  cmp r6,#0x66
0ca3a2  jmpr cc_ULE,0x0ca3ae
0ca3a4  movb RL6,#0x66
0ca3a8  movb [r8+#0x155],RL6
0ca3ac  jmpr cc_UC,0x0ca3b6
0ca3ae  LAB_0ca3ae: mov r6,[r8+#0x146]
0ca3b2  movb [r8+#0x155],RL6
0ca3b6  LAB_0ca3b6: mov r6,[r8+#0x148]
0ca3ba  mov r12,r6
0ca3bc  mov r13,#0x0
0ca3be  mov r14,[r9]
0ca3c0  calls 0x0a4528
0ca3c4  mov [r8+#0x148],r4
0ca3c8  mov r6,[r8+#0x14a]
0ca3cc  mov r12,r6
0ca3ce  mov r13,#0x0
0ca3d0  mov r14,[r9]
0ca3d2  calls 0x0a4528
0ca3d6  mov [r8+#0x14a],r4
0ca3da  mov r9,[r8+#0x148]
0ca3de  cmp r9,#0x66
0ca3e2  jmpr cc_ULE,0x0ca3ee
0ca3e4  movb RL6,#0x66
0ca3e8  movb [r8+#0x156],RL6
0ca3ec  jmpr cc_UC,0x0ca3f8
0ca3ee  LAB_0ca3ee: mov r9,[r8+#0x148]
0ca3f2  mov r6,r9
0ca3f4  movb [r8+#0x156],RL6
0ca3f8  LAB_0ca3f8: mov r9,[r8+#0x14a]
0ca3fc  cmp r9,#0x66
0ca400  jmpr cc_ULE,0x0ca40c
0ca402  movb RL6,#0x66
0ca406  movb [r8+#0x157],RL6
0ca40a  jmpr cc_UC,0x0ca424
0ca40c  LAB_0ca40c: mov r9,[r8+#0x14a]
0ca410  mov r6,r9
0ca412  movb [r8+#0x157],RL6
0ca416  jmpr cc_UC,0x0ca424
0ca418  LAB_0ca418: movb RL6,#0x0
0ca41a  movb [r8+#0x11e],RL6
0ca41e  mov r9,#0x0
0ca420  mov [r8+#0x136],r9
0ca424  LAB_0ca424: mov r6,[r0+]
0ca426  mov r7,[r0+]
0ca428  mov r8,[r0+]
0ca42a  mov r9,[r0+]
0ca42c  rets
*/
