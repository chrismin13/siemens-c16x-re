// can_tx_231_gear_ratio @ 0a5888  (446 bytes)

/* CAN1 TX 0x231 (10 ms, 7B, table 0x912D0[3]): packs gear (0xE341 / AT 0xE0A0), gear ratio (0xD33A
   / AT 0xC96E), converter eff (100 / 0xE0BB), wheel torque 0xE0B6, shift-step map 0x91D0A
   (0xF57D0), and clutch/neutral bits */

void can_tx_231_gear_ratio(void)

{
  uint uVar1;
  byte bVar2;
  char cVar3;
  undefined1 uVar4;
  undefined2 uVar5;
  ushort uVar6;
  ushort uVar7;
  bool bVar8;
  
  DAT_00c938 = 0;
  uVar6 = v_sys_cfg_flags;
  if ((uVar6 & 8) == 0) {
    uVar6 = v_can_rx_flags_c;
    if (((uVar6 & 4) == 0) && (uVar6 = v_mon_flags_fd2c, (uVar6 & 0x40) == 0)) {
      uVar6 = v_can_rx_flags_a;
      if ((uVar6 & 0x100) == 0) {
        cVar3 = v_gbox_gear_esp;
      }
      else {
        cVar3 = '\x0e';
      }
    }
    else {
      cVar3 = '\x0f';
    }
  }
  else {
    cVar3 = DAT_00e0a0;
  }
  bVar2 = DAT_00c938;
  DAT_00c938 = bVar2 | cVar3 << 4;
  uVar7 = 0;
  uVar6 = v_can_rx_flags_a;
  if ((uVar6 & 0x200) != 0) {
    uVar6 = v_sys_cfg_flags;
    if ((uVar6 & 8) == 0) {
      uVar6 = v_can_rx_flags_c;
      if (((uVar6 & 4) == 0) && (uVar6 = v_mon_flags_fd2c, (uVar6 & 0x40) == 0)) {
        uVar7 = v_gbox_ratio_nom;
      }
      else {
        uVar7 = 0xfff;
      }
    }
    else {
      uVar6 = v_can_tcm_gear_ratio;
      if (uVar6 == 0xfff) {
        uVar7 = 0xfff;
      }
      else if (uVar6 < 10) {
        uVar7 = 10;
      }
      else {
        uVar7 = v_can_tcm_gear_ratio;
      }
    }
  }
  bVar2 = DAT_00c938;
  DAT_00c938 = bVar2 | (byte)(uVar7 >> 8);
  DAT_00c939 = (char)uVar7;
  uVar4 = 0;
  uVar6 = v_can_rx_flags_a;
  if ((uVar6 & 0x200) != 0) {
    uVar6 = v_sys_cfg_flags;
    if ((uVar6 & 8) == 0) {
      uVar4 = 100;
    }
    else {
      uVar4 = DAT_00e0bb;
    }
  }
  DAT_00c93a = uVar4;
  DAT_00c93b = 0xff;
  uVar6 = v_can_rx_flags_a;
  if ((uVar6 & 0x200) != 0) {
    uVar6 = v_sys_cfg_flags;
    if ((uVar6 & 8) == 0) {
      uVar6 = v_can_rx_flags_c;
      if (((uVar6 & 4) == 0) && (uVar6 = v_mon_flags_fd2c, (uVar6 & 0x40) == 0)) {
        uVar6 = DAT_00d342;
        uVar1 = (uint)uVar6 * (uint)uVar7 >> 5;
        uVar6 = lib_div_u32_u16_rnd_sat((short)uVar1,(short)(uVar1 >> 0x10),100);
        if (uVar6 < 0xff) {
          uVar4 = (undefined1)uVar6;
        }
        else {
          uVar4 = 0xfe;
        }
        DAT_00e0b6 = uVar4;
      }
      else {
        DAT_00e0b6 = 0xff;
      }
    }
    else {
      uVar6 = v_can_rx_flags_a;
      if ((uVar6 & 0x400) == 0) {
        uVar5 = DAT_00c94e;
        uVar5 = lib_sub_sat_u16(uVar5,0x200);
        cVar3 = lib_u16_to_u8_sat(uVar5);
        DAT_00e0b6 = cVar3;
        if (cVar3 == -1) {
          DAT_00e0b6 = 0xfe;
        }
      }
      else {
        DAT_00e0b6 = 0xff;
      }
    }
  }
  uVar4 = DAT_00e0b6;
  DAT_00c93c = uVar4;
  uVar6 = v_sys_cfg_flags;
  if ((uVar6 & 8) == 0) {
    uVar4 = v_gear_mt;
    uVar4 = lib_step1d_u8_x8(0x5d0a,uVar4);
  }
  else {
    uVar4 = DAT_00e0bc;
  }
  DAT_00c93d = uVar4;
  DAT_00c93e = 0;
  uVar6 = v_sys_cfg_flags;
  if ((uVar6 & 8) == 0) {
    uVar6 = v_tq_flags_a;
    uVar6 = (uVar6 & 0x20) >> 5;
  }
  else {
    uVar6 = PSW;
    uVar7 = PSW;
    PSW = uVar7 & 0xffbf | ((uVar6 & 8) >> 3 ^ 1) << 6;
    uVar6 = PSW;
    uVar6 = (uVar6 & 0x40) >> 6;
  }
  if (uVar6 != 0) {
    bVar2 = DAT_00c93e;
    DAT_00c93e = bVar2 | 0x40;
  }
  uVar6 = v_sys_cfg_flags;
  if ((uVar6 & 8) == 0) {
    bVar8 = true;
  }
  else {
    cVar3 = DAT_00e09f;
    if (cVar3 == '\x03') {
      bVar8 = true;
    }
    else {
      bVar8 = false;
    }
  }
  uVar5 = v_mon_flags_fd22;
  uVar6 = v_mon_flags_fd22;
  v_mon_flags_fd22 = uVar6 & 0xff7f | (ushort)bVar8 << 7;
  if (bVar8) {
    bVar2 = DAT_00c93e;
    DAT_00c93e = bVar2 | 0x80;
  }
  return;
}


/* ---- disassembly ----
0a5888  mov [-r0],r9
0a588a  mov [-r0],r8
0a588c  mov [-r0],r7
0a588e  mov [-r0],r6
0a5890  movb 0xc938,0xff1c
0a5894  jnb 0xfdf4.0x3,0x0a589e
0a5898  movb RL6,0xe0a0
0a589c  jmpr cc_UC,0x0a58be
0a589e  LAB_0a589e: mov r4,0xc94a
0a58a2  jb r4.0x2,0x0a58aa
0a58a6  jnb 0xfd2c.0x6,0x0a58ae
0a58aa  LAB_0a58aa: movb RL6,#0xf
0a58ac  jmpr cc_UC,0x0a58be
0a58ae  LAB_0a58ae: mov r4,0xc946
0a58b2  jnb r4.0x8,0x0a58ba
0a58b6  movb RL6,#0xe
0a58b8  jmpr cc_UC,0x0a58be
0a58ba  LAB_0a58ba: movb RL6,0xe341
0a58be  LAB_0a58be: movbz r4,RL6
0a58c0  shl r4,#0x4
0a58c2  orb 0xc938,RL4
0a58c6  mov r8,#0x0
0a58c8  mov r4,0xc946
0a58cc  jnb r4.0x9,0x0a590c
0a58d0  jnb 0xfdf4.0x3,0x0a58f0
0a58d4  mov r5,0xc96e
0a58d8  cmp r5,#0xfff
0a58dc  jmpr cc_EQ,0x0a5908
0a58de  cmp r5,#0xa
0a58e2  jmpr cc_C,0x0a58ec
0a58e4  jmpr cc_UC,0x0a58e6
0a58e6  LAB_0a58e6: mov r8,0xc96e
0a58ea  jmpr cc_UC,0x0a58ee
0a58ec  LAB_0a58ec: mov r8,#0xa
0a58ee  LAB_0a58ee: jmpr cc_UC,0x0a590c
0a58f0  LAB_0a58f0: mov r4,0xc94a
0a58f4  jb r4.0x2,0x0a58fc
0a58f8  jnb 0xfd2c.0x6,0x0a5902
0a58fc  LAB_0a58fc: mov r8,#0xfff
0a5900  jmpr cc_UC,0x0a590c
0a5902  LAB_0a5902: mov r8,0xd33a
0a5906  jmpr cc_UC,0x0a590c
0a5908  LAB_0a5908: mov r8,#0xfff
0a590c  LAB_0a590c: mov r4,r8
0a590e  shr r4,#0x8
0a5910  orb 0xc938,RL4
0a5914  mov r4,r8
0a5916  movb 0xc939,RL4
0a591a  movb RL6,#0x0
0a591c  mov r4,0xc946
0a5920  jnb r4.0x9,0x0a5932
0a5924  jb 0xfdf4.0x3,0x0a592e
0a5928  movb RL6,#0x64
0a592c  jmpr cc_UC,0x0a5932
0a592e  LAB_0a592e: movb RL6,0xe0bb
0a5932  LAB_0a5932: movb RL4,RL6
0a5934  movb 0xc93a,RL4
0a5938  movb 0xc93b,0xff1e
0a593c  mov r4,0xc946
0a5940  jnb r4.0x9,0x0a59c4
0a5944  jnb 0xfdf4.0x3,0x0a5976
0a5948  mov r5,0xc946
0a594c  jb r5.0xa,0x0a59c0
0a5950  mov r12,0xc94e
0a5954  mov r13,#0x200
0a5958  calls 0x09909e
0a595c  mov r12,r4
0a595e  calls 0x098fac
0a5962  movb 0xe0b6,RL4
0a5966  cmpb RL4,#0xfe
0a596a  jmpr cc_ULE,0x0a59c4
0a596c  movb RL5,#0xfe
0a5970  movb 0xe0b6,RL5
0a5974  jmpr cc_UC,0x0a59c4
0a5976  LAB_0a5976: mov r4,0xc94a
0a597a  jb r4.0x2,0x0a5982
0a597e  jnb 0xfd2c.0x6,0x0a5988
0a5982  LAB_0a5982: movb 0xe0b6,0xff1e
0a5986  jmpr cc_UC,0x0a59c4
0a5988  LAB_0a5988: mov r12,0xd342
0a598c  mulu r12,r8
0a598e  mov r13,0xfe0c
0a5992  mov r12,0xfe0e
0a5996  mov r4,r13
0a5998  shr r12,#0x5
0a599a  shr r13,#0x5
0a599c  shl r4,#0xb
0a599e  or r12,r4
0a59a0  mov r14,#0x64
0a59a4  calls 0x09888e
0a59a8  mov r7,r4
0a59aa  cmp r7,#0xff
0a59ae  jmpr cc_NC,0x0a59b6
0a59b0  jmpr cc_UC,0x0a59b2
0a59b2  LAB_0a59b2: mov r4,r7
0a59b4  jmpr cc_UC,0x0a59ba
0a59b6  LAB_0a59b6: movb RL4,#0xfe
0a59ba  LAB_0a59ba: movb 0xe0b6,RL4
0a59be  jmpr cc_UC,0x0a59c4
0a59c0  LAB_0a59c0: movb 0xe0b6,0xff1e
0a59c4  LAB_0a59c4: movb RL4,0xe0b6
0a59c8  movb 0xc93c,RL4
0a59cc  jnb 0xfdf4.0x3,0x0a59d6
0a59d0  movb RL6,0xe0bc
0a59d4  jmpr cc_UC,0x0a59e4
0a59d6  LAB_0a59d6: mov r12,#0x5d0a
0a59da  movbz r13,0xe062
0a59de  calls 0x09836c
0a59e2  movb RL6,RL4
0a59e4  LAB_0a59e4: movb RL4,RL6
0a59e6  movb 0xc93d,RL4
0a59ea  movb 0xc93e,0xff1c
0a59ee  jnb 0xfdf4.0x3,0x0a5a06
0a59f2  mov r4,0xc94a
0a59f6  shr r4,#0x4
0a59f8  and r4,#0x1
0a59fa  cmp r4,#0x0
0a59fc  bmovn 0xff10.0x6,0xff10.0x3
0a5a00  bmov r9.0x0,0xff10.0x6
0a5a04  jmpr cc_UC,0x0a5a0a
0a5a06  LAB_0a5a06: bmov r9.0x0,0xfd80.0x5
0a5a0a  LAB_0a5a0a: jnb r9.0x0,0x0a5a16
0a5a0e  movb RL4,#0x40
0a5a12  orb 0xc93e,RL4
0a5a16  LAB_0a5a16: jnb 0xfdf4.0x3,0x0a5a2a
0a5a1a  movb RL4,0xe09f
0a5a1e  cmpb RL4,#0x3
0a5a20  jmpr cc_NE,0x0a5a26
0a5a22  bset r9.0x0
0a5a24  jmpr cc_UC,0x0a5a2c
0a5a26  LAB_0a5a26: bclr r9.0x0
0a5a28  jmpr cc_UC,0x0a5a2c
0a5a2a  LAB_0a5a2a: bset r9.0x0
0a5a2c  LAB_0a5a2c: bmov 0xfd22.0x7,r9.0x0
0a5a30  jnb r9.0x0,0x0a5a3c
0a5a34  movb RL4,#0x80
0a5a38  orb 0xc93e,RL4
0a5a3c  LAB_0a5a3c: mov r6,[r0+]
0a5a3e  mov r7,[r0+]
0a5a40  mov r8,[r0+]
0a5a42  mov r9,[r0+]
0a5a44  rets
*/
