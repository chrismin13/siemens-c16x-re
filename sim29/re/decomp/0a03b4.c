// brk_sw_diag_10ms @ 0a03b4  (434 bytes)

/* 10 ms Q1 (task 0x0E 0d27fa, /25 = 250 ms) brake switch plausibility monitor: computes VSS
   deceleration 0xF3CC (0xAF offset), above gear 0xF196E & decel<0xF21CC verifies CAN vs wired brake
   switch (0xC946.3 vs 0xFD1E.4) -> DTC 0x04 (P0571) */

void brk_sw_diag_10ms(void)

{
  short sVar1;
  char cVar2;
  ushort uVar3;
  undefined2 uVar4;
  ushort uVar5;
  byte bVar6;
  byte bVar7;
  
  uVar3 = Ram00fdc8;
  uVar5 = v_eng_thst_flags;
  v_eng_thst_flags = uVar5 & 0xffef | ((uVar3 & 2) >> 1) << 4;
  cVar2 = v_brk_diag_div;
  if (cVar2 == '\x19') {
    v_brk_diag_div = 1;
    bVar6 = 0;
    uVar5 = DAT_00fdaa;
    if (((uVar5 & 0x1000) != 0) && (uVar5 = v_vss_tc_flags, (uVar5 & 0x10) == 0)) {
      bVar6 = 0x10;
      uVar5 = DAT_00d474;
      if (DAT_0f2218 < uVar5) {
        if (uVar5 < DAT_00f5d8) {
          sVar1 = DAT_00d474;
          DAT_00f5d6 = (DAT_00f5d8 - sVar1) / 7;
          uVar5 = DAT_00f5d6;
          if (0xff < DAT_00f5d6) {
            uVar5 = 0xff;
          }
          v_brk_diag_decel = lib_sub_sat_u8(0xaf,uVar5 & 0xff);
        }
        else {
          DAT_00f5d6 = (uVar5 - DAT_00f5d8) / 7;
          uVar5 = DAT_00f5d6;
          if (0xff < DAT_00f5d6) {
            uVar5 = 0xff;
          }
          v_brk_diag_decel = lib_add_sat_u8(0xaf,uVar5 & 0xff);
        }
      }
      else {
        v_brk_diag_decel = 0xaf;
      }
      DAT_00f5d8 = DAT_00d474;
      uVar5 = v_sys_cfg_flags;
      if ((uVar5 & 8) == 0) {
        bVar7 = v_gear_mt;
      }
      else {
        bVar7 = v_gear_at;
      }
      if ((DAT_0f196e < bVar7) && (v_brk_diag_decel < DAT_0f21cc)) {
        uVar5 = v_can_rx_flags_a;
        uVar3 = v_eng_thst_flags;
        if ((uVar3 & 0x10) >> 4 != (uVar5 >> 3 & 1)) {
          bVar6 = 0x11;
        }
      }
      else {
        bVar6 = 0;
      }
    }
    sVar1 = (short)(bVar6 & 0x10) >> 4;
    *(ushort *)((uint3)((ushort)PTR_DAT_092344 & 0x3fff) + 0xf0000) =
         *(ushort *)((uint3)((ushort)PTR_DAT_092344 & 0x3fff) + 0xf0000) & 0xffef | sVar1 << 4;
    if ((sVar1 != 0) &&
       (((*(ushort *)((uint3)((ushort)PTR_DAT_092344 & 0x3fff) + 0xf0000) & 0x200) == 0 ||
        ((bVar6 & 0xf) != 0)))) {
      obd_fault_report_deb(4,bVar6,DAT_0f170a,DAT_0f1760,1);
      uVar4 = PSW;
    }
    uVar4 = PSW;
    uVar5 = PSW;
    uVar3 = PSW;
    PSW = uVar3 & 0xffbf | ((uVar5 & 8) >> 3 ^ 1) << 6;
    uVar4 = v_eng_thst_flags;
    uVar3 = PSW;
    uVar5 = v_eng_thst_flags;
    v_eng_thst_flags = uVar5 & 0xff7f | ((uVar3 & 0x40) >> 6) << 7;
  }
  else {
    cVar2 = v_brk_diag_div;
    v_brk_diag_div = cVar2 + '\x01';
  }
  uVar5 = v_eng_thst_flags;
  uVar3 = v_eng_thst_flags;
  v_eng_thst_flags = uVar3 & 0xfeff | ((uVar5 & 0x100) >> 8 ^ 1) << 8;
  uVar5 = v_eng_thst_flags;
  if (((uVar5 & 0x100) != 0) && (uVar5 = DAT_00fdaa, (uVar5 & 0x1000) != 0)) {
    uVar4 = v_sys_cfg_flags;
    uVar5 = v_eng_thst_flags;
    uVar3 = v_sys_cfg_flags;
    v_sys_cfg_flags = uVar3 & 0xffdf | ((uVar5 & 0x80) >> 7) << 5;
  }
  uVar5 = v_can_rx_flags_a;
  if ((((uVar5 & 8) == 0) && (uVar5 = v_eng_thst_flags, (uVar5 & 0x10) == 0)) &&
     (uVar5 = v_mon_ped_flags, (uVar5 & 0x200) == 0)) {
    uVar5 = PSW;
    PSW = uVar5 & 0xffbf;
  }
  else {
    uVar5 = PSW;
    PSW = uVar5 | 0x40;
  }
  uVar4 = v_eng_thst_flags;
  uVar3 = PSW;
  uVar5 = v_eng_thst_flags;
  v_eng_thst_flags = uVar5 & 0xffbf | uVar3 & 0x40;
  return;
}


/* ---- disassembly ----
0a03b4  mov [-r0],r7
0a03b6  mov [-r0],r6
0a03b8  bmov 0xfd1e.0x4,0xfdc8.0x1
0a03bc  movb RL4,0xe066
0a03c0  cmpb RL4,#0x19
0a03c4  jmpa cc_NE,0x0a052c
0a03c8  movb RL5,#0x1
0a03ca  movb 0xe066,RL5
0a03ce  movb RL6,#0x0
0a03d0  jb 0xfdaa.0xc,0x0a03d8
0a03d4  jmpa cc_UC,0x0a04b6
0a03d8  LAB_0a03d8: jnb 0xfd8c.0x4,0x0a03e0
0a03dc  jmpa cc_UC,0x0a04b6
0a03e0  LAB_0a03e0: movb RL6,#0x10
0a03e4  mov r4,0xd474
0a03e8  cmp r4,0x2218
0a03ec  jmpr cc_ULE,0x0a046c
0a03ee  cmp r4,0xf5d8
0a03f2  jmpr cc_C,0x0a042e
0a03f4  sub r4,0xf5d8
0a03f8  mov 0xf5d6,r4
0a03fc  mov r5,#0x7
0a03fe  mov 0xfe0e,r4
0a0402  divu r5
0a0404  mov r4,0xfe0e
0a0408  mov 0xf5d6,r4
0a040c  mov r12,#0xaf
0a0410  cmp r4,#0xff
0a0414  jmpr cc_ULE,0x0a041e
0a0416  jmpr cc_UC,0x0a0418
0a0418  LAB_0a0418: mov r4,#0xff
0a041c  jmpr cc_UC,0x0a0422
0a041e  LAB_0a041e: mov r4,0xf5d6
0a0422  LAB_0a0422: movbz r13,RL4
0a0424  calls 0x09853e
0a0428  movb 0xf3cc,RL4
0a042c  jmpr cc_UC,0x0a0474
0a042e  LAB_0a042e: mov r4,0xf5d8
0a0432  sub r4,0xd474
0a0436  mov 0xf5d6,r4
0a043a  mov r5,#0x7
0a043c  mov 0xfe0e,r4
0a0440  divu r5
0a0442  mov r4,0xfe0e
0a0446  mov 0xf5d6,r4
0a044a  mov r12,#0xaf
0a044e  cmp r4,#0xff
0a0452  jmpr cc_ULE,0x0a045c
0a0454  jmpr cc_UC,0x0a0456
0a0456  LAB_0a0456: mov r4,#0xff
0a045a  jmpr cc_UC,0x0a0460
0a045c  LAB_0a045c: mov r4,0xf5d6
0a0460  LAB_0a0460: movbz r13,RL4
0a0462  calls 0x099064
0a0466  movb 0xf3cc,RL4
0a046a  jmpr cc_UC,0x0a0474
0a046c  LAB_0a046c: movb RL4,#0xaf
0a0470  movb 0xf3cc,RL4
0a0474  LAB_0a0474: mov r4,0xd474
0a0478  mov 0xf5d8,r4
0a047c  jnb 0xfdf4.0x3,0x0a0486
0a0480  movb RL7,0xe063
0a0484  jmpr cc_UC,0x0a048a
0a0486  LAB_0a0486: movb RL7,0xe062
0a048a  LAB_0a048a: cmpb RL7,0x196e
0a048e  jmpr cc_ULE,0x0a04ae
0a0490  movb RL4,0xf3cc
0a0494  cmpb RL4,0x21cc
0a0498  jmpr cc_NC,0x0a04ae
0a049a  mov r4,0xc946
0a049e  shr r4,#0x3
0a04a0  and r4,#0x1
0a04a2  mov r5,#0x0
0a04a4  bmov r5.0x0,0xfd1e.0x4
0a04a8  cmp r5,r4
0a04aa  jmpr cc_EQ,0x0a04b6
0a04ac  jmpr cc_UC,0x0a04b2
0a04ae  LAB_0a04ae: movb RL6,#0x0
0a04b0  jmpr cc_UC,0x0a04b6
0a04b2  LAB_0a04b2: movb RL6,#0x11
0a04b6  LAB_0a04b6: movbz r4,RL6
0a04b8  and r4,#0x10
0a04bc  ashr r4,#0x4
0a04be  mov r5,0x6344
0a04c2  and r4,#0x1
0a04c4  shl r4,#0x4
0a04c6  mov r2,[r5]
0a04c8  and r2,#0xffef
0a04cc  or r2,r4
0a04ce  shr r4,#0x4
0a04d0  mov [r5],r2
0a04d2  cmp r4,#0x0
0a04d4  jmpr cc_EQ,0x0a0514
0a04d6  jmpr cc_UC,0x0a04d8
0a04d8  LAB_0a04d8: mov r4,0x6344
0a04dc  mov r5,[r4]
0a04de  jnb r5.0x9,0x0a04f4
0a04e2  jmpr cc_UC,0x0a04e4
0a04e4  LAB_0a04e4: movbz r4,RL6
0a04e6  and r4,#0xf
0a04ea  cmp r4,#0x0
0a04ec  jmpr cc_NE,0x0a04f4
0a04ee  jmpr cc_UC,0x0a04f0
0a04f0  LAB_0a04f0: movb RL4,#0x0
0a04f2  jmpr cc_UC,0x0a0510
0a04f4  LAB_0a04f4: mov r4,#0x1
0a04f6  mov [-r0],r4
0a04f8  mov r12,#0x4
0a04fa  movbz r13,RL6
0a04fc  movbz r14,0x170a
0a0500  movbz r15,0x1760
0a0504  calls 0x0ae28c
0a0508  add r0,#0x2
0a050a  movb RL4,#0x0
0a050c  bmov r4.0x0,0xff10.0x6
0a0510  LAB_0a0510: movbs r4,RL4
0a0512  jmpr cc_UC,0x0a0520
0a0514  LAB_0a0514: mov r4,0x6344
0a0518  mov r5,[r4]
0a051a  shr r5,#0x8
0a051c  and r5,#0x1
0a051e  mov r4,r5
0a0520  LAB_0a0520: cmp r4,#0x0
0a0522  bmovn 0xff10.0x6,0xff10.0x3
0a0526  bmov 0xfd1e.0x7,0xff10.0x6
0a052a  jmpr cc_UC,0x0a0530
0a052c  LAB_0a052c: subb 0xe066,0xff1e
0a0530  LAB_0a0530: bxor 0xfd1e.0x8,0xfd1e.0x0
0a0534  jnb 0xfd1e.0x8,0x0a0540
0a0538  jnb 0xfdaa.0xc,0x0a0540
0a053c  bmov 0xfdf4.0x5,0xfd1e.0x7
0a0540  LAB_0a0540: mov r4,0xc946
0a0544  jb r4.0x3,0x0a0556
0a0548  jmpr cc_UC,0x0a054a
0a054a  LAB_0a054a: jb 0xfd1e.0x4,0x0a0556
0a054e  jmpr cc_UC,0x0a0550
0a0550  LAB_0a0550: jb 0xfd64.0x9,0x0a0556
0a0554  jmpr cc_UC,0x0a055a
0a0556  LAB_0a0556: bset 0xff10.0x6
0a0558  jmpr cc_UC,0x0a055c
0a055a  LAB_0a055a: bclr 0xff10.0x6
0a055c  LAB_0a055c: bmov 0xfd1e.0x6,0xff10.0x6
0a0560  mov r6,[r0+]
0a0562  mov r7,[r0+]
0a0564  rets
*/
