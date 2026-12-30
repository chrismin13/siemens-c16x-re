// sens_pedal_brk_ovr_diag @ 0d0fc2  (434 bytes)

/* Called by 0d04d4: brake-throttle override SM (gated by 0xF229B: 1 Focus/Morgan, 0 Caterham
   7U1LBA/7M51AZB): steady pedal >61/1023 + brake + >1216 rpm + >2 km/h for 500 ms -> sets 0xFD62.7
   (ramps pedal to 0) & reports DTC 0x2A via 0ae28c */

void sens_pedal_brk_ovr_diag(void)

{
  ushort uVar1;
  short sVar2;
  undefined2 uVar3;
  short sVar4;
  byte bVar5;
  char cVar6;
  ushort uVar7;
  ushort uVar8;
  
  uVar8 = v_mon_ped_flags;
  if (((uVar8 & 0x200) == 0) && (c_ped_brk_ovr_en != '\0')) {
    uVar8 = 0x10;
    sVar2 = v_pedal_arb_10b;
    sVar4 = DAT_00d220;
    if ((DAT_0f1d66 < sVar2 - sVar4) || (sVar2 - sVar4 < DAT_0f1d64)) {
      DAT_00e2df = c_ped_brk_ovr_steady_t;
      uVar3 = v_pedal_arb_10b;
      DAT_00d220 = uVar3;
    }
    else {
      cVar6 = DAT_00e2df;
      if (cVar6 != '\0') {
        DAT_00e2df = cVar6 + -1;
      }
    }
    cVar6 = DAT_00e2df;
    if (cVar6 == '\0') {
      uVar1 = v_pedal_flags_b;
      v_pedal_flags_b = uVar1 | 0x100;
    }
    else {
      uVar1 = v_pedal_flags_b;
      v_pedal_flags_b = uVar1 & 0xfeff;
    }
    uVar1 = v_pedal_flags_b;
    if (((((uVar1 & 0x100) == 0) || (sVar2 = v_pedal_arb_10b, sVar2 == 0)) ||
        ((uVar1 = v_mon_ped_flags, (uVar1 & 0x20) != 0 &&
         (uVar1 = v_eng_thst_flags, (uVar1 & 0x10) == 0)))) ||
       ((uVar1 = v_mon_ped_flags, (uVar1 & 0x40) != 0 &&
        (uVar1 = v_can_rx_flags_a, (uVar1 & 8) == 0)))) {
      uVar1 = v_mon_ped_flags;
      v_mon_ped_flags = uVar1 | 0x100;
    }
    else {
      uVar1 = v_mon_ped_flags;
      v_mon_ped_flags = uVar1 & 0xfeff;
    }
    uVar1 = v_mon_ped_flags;
    if ((uVar1 & 0x100) != 0) {
      DAT_00e2e0 = c_ped_brk_ovr_delay;
      uVar1 = v_pedal_flags_b;
      v_pedal_flags_b = uVar1 & 0xfdff;
      uVar1 = v_pedal_flags_b;
      v_pedal_flags_b = uVar1 & 0xfbff;
    }
    uVar1 = v_mon_ped_flags;
    if (((uVar1 & 0x20) == 0) && (uVar1 = v_eng_thst_flags, (uVar1 & 0x10) != 0)) {
      uVar1 = v_pedal_flags_b;
      v_pedal_flags_b = uVar1 | 0x200;
    }
    uVar1 = v_mon_ped_flags;
    if (((uVar1 & 0x40) == 0) && (uVar1 = v_can_rx_flags_a, (uVar1 & 8) != 0)) {
      uVar1 = v_pedal_flags_b;
      v_pedal_flags_b = uVar1 | 0x400;
    }
    uVar1 = v_pedal_flags_b;
    if ((((((uVar1 & 0x200) != 0) || (uVar1 = v_pedal_flags_b, (uVar1 & 0x400) != 0)) &&
         (bVar5 = v_rpm_u8, c_ped_brk_ovr_rpm < bVar5)) &&
        (((bVar5 = v_vss_kmh, c_ped_brk_ovr_vss < bVar5 &&
          (uVar1 = v_vss_tc_flags, (uVar1 & 0x10) == 0)) ||
         (uVar1 = v_vss_tc_flags, (uVar1 & 0x10) != 0)))) &&
       ((uVar1 = v_pedal_arb_10b, c_ped_brk_ovr_min < uVar1 && (cVar6 = DAT_00e2e0, cVar6 != '\0')))
       ) {
      DAT_00e2e0 = cVar6 + -1;
    }
    cVar6 = DAT_00e2e0;
    if ((cVar6 == '\0') && (uVar1 = v_mon_ped_flags, (uVar1 & 0x1000) != 0)) {
      uVar1 = v_pedal_flags_b;
      v_pedal_flags_b = uVar1 | 0x80;
    }
    else {
      uVar1 = v_pedal_flags_b;
      v_pedal_flags_b = uVar1 & 0xff7f;
    }
    uVar1 = v_eng_thst_flags;
    uVar7 = v_mon_ped_flags;
    v_mon_ped_flags = uVar7 & 0xffdf | ((uVar1 & 0x10) >> 4) << 5;
    uVar1 = PSW;
    uVar7 = PSW;
    PSW = uVar7 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
    uVar7 = PSW;
    uVar1 = v_mon_ped_flags;
    v_mon_ped_flags = uVar1 & 0xffbf | uVar7 & 0x40;
    uVar1 = v_pedal_flags_b;
    if ((uVar1 & 0x80) != 0) {
      uVar8 = 0x11;
    }
  }
  else {
    uVar8 = 0;
  }
  *(ushort *)((uint3)((ushort)PTR_DAT_0924c0 & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)((ushort)PTR_DAT_0924c0 & 0x3fff) + 0xf0000) & 0xffef | (uVar8 >> 4) << 4;
  if ((uVar8 >> 4 != 0) &&
     (((*(ushort *)((uint3)((ushort)PTR_DAT_0924c0 & 0x3fff) + 0xf0000) & 0x200) == 0 ||
      ((uVar8 & 0xf) != 0)))) {
    obd_fault_report_deb(0x2a,uVar8,DAT_0f1738,DAT_0f178e,1);
    uVar3 = PSW;
  }
  uVar3 = PSW;
  uVar8 = PSW;
  uVar1 = PSW;
  PSW = uVar1 & 0xffbf | ((uVar8 & 8) >> 3 ^ 1) << 6;
  uVar3 = v_pedal_flags_a;
  uVar1 = PSW;
  uVar8 = v_pedal_flags_a;
  v_pedal_flags_a = uVar8 & 0x7fff | ((uVar1 & 0x40) >> 6) << 0xf;
  uVar3 = PSW;
  uVar8 = PSW;
  uVar1 = PSW;
  PSW = uVar1 & 0xffbf | ((uVar8 & 8) >> 3 ^ 1) << 6;
  uVar3 = v_pedal_flags_b;
  uVar1 = PSW;
  uVar8 = v_pedal_flags_b;
  v_pedal_flags_b = uVar8 & 0xffdf | ((uVar1 & 0x40) >> 6) << 5;
  DAT_00e2de = (byte)*(undefined2 *)((uint3)((ushort)PTR_DAT_0924c0 & 0x3fff) + 0xf0000) & 0xf;
  return;
}


/* ---- disassembly ----
0d0fc2  mov [-r0],r9
0d0fc4  mov [-r0],r6
0d0fc6  jnb 0xfd64.0x9,0x0d0fce
0d0fca  jmpa cc_UC,0x0d10da
0d0fce  LAB_0d0fce: movb RL4,0x229b
0d0fd2  cmpb RL4,#0x0
0d0fd4  jmpa cc_EQ,0x0d10da
0d0fd8  mov r9,#0x10
0d0fdc  mov r6,0xd202
0d0fe0  sub r6,0xd220
0d0fe4  cmp r6,0x1d66
0d0fe8  jmpr cc_SGT,0x0d0ff0
0d0fea  cmp r6,0x1d64
0d0fee  jmpr cc_SGE,0x0d1002
0d0ff0  LAB_0d0ff0: movb RL4,0x190a
0d0ff4  movb 0xe2df,RL4
0d0ff8  mov r4,0xd202
0d0ffc  mov 0xd220,r4
0d1000  jmpr cc_UC,0x0d1010
0d1002  LAB_0d1002: movb RL4,0xe2df
0d1006  cmpb RL4,#0x0
0d1008  jmpr cc_EQ,0x0d1010
0d100a  subb RL4,#0x1
0d100c  movb 0xe2df,RL4
0d1010  LAB_0d1010: movb RL4,0xe2df
0d1014  cmpb RL4,#0x0
0d1016  jmpr cc_NE,0x0d101c
0d1018  bset 0xfd62.0x8
0d101a  jmpr cc_UC,0x0d101e
0d101c  LAB_0d101c: bclr 0xfd62.0x8
0d101e  LAB_0d101e: jnb 0xfd62.0x8,0x0d103e
0d1022  mov r4,0xd202
0d1026  cmp r4,#0x0
0d1028  jmpr cc_EQ,0x0d103e
0d102a  jnb 0xfd64.0x5,0x0d1032
0d102e  jnb 0xfd1e.0x4,0x0d103e
0d1032  LAB_0d1032: jnb 0xfd64.0x6,0x0d1042
0d1036  mov r4,0xc946
0d103a  jb r4.0x3,0x0d1042
0d103e  LAB_0d103e: bset 0xfd64.0x8
0d1040  jmpr cc_UC,0x0d1044
0d1042  LAB_0d1042: bclr 0xfd64.0x8
0d1044  LAB_0d1044: jnb 0xfd64.0x8,0x0d1054
0d1048  movb RL4,0x190b
0d104c  movb 0xe2e0,RL4
0d1050  bclr 0xfd62.0x9
0d1052  bclr 0xfd62.0xa
0d1054  LAB_0d1054: jb 0xfd64.0x5,0x0d105e
0d1058  jnb 0xfd1e.0x4,0x0d105e
0d105c  bset 0xfd62.0x9
0d105e  LAB_0d105e: jb 0xfd64.0x6,0x0d106c
0d1062  mov r4,0xc946
0d1066  jnb r4.0x3,0x0d106c
0d106a  bset 0xfd62.0xa
0d106c  LAB_0d106c: jb 0xfd62.0x9,0x0d1074
0d1070  jnb 0xfd62.0xa,0x0d10a8
0d1074  LAB_0d1074: movb RL4,0xe2c0
0d1078  cmpb RL4,0x1d10
0d107c  jmpr cc_ULE,0x0d10a8
0d107e  movb RL5,0xe39e
0d1082  cmpb RL5,0x21f4
0d1086  jmpr cc_ULE,0x0d108c
0d1088  jnb 0xfd8c.0x4,0x0d1090
0d108c  LAB_0d108c: jnb 0xfd8c.0x4,0x0d10a8
0d1090  LAB_0d1090: mov r4,0xd202
0d1094  cmp r4,0x1d60
0d1098  jmpr cc_ULE,0x0d10a8
0d109a  movb RL4,0xe2e0
0d109e  cmpb RL4,#0x0
0d10a0  jmpr cc_EQ,0x0d10a8
0d10a2  subb RL4,#0x1
0d10a4  movb 0xe2e0,RL4
0d10a8  LAB_0d10a8: movb RL4,0xe2e0
0d10ac  cmpb RL4,#0x0
0d10ae  jmpr cc_NE,0x0d10b8
0d10b0  jnb 0xfd64.0xc,0x0d10b8
0d10b4  bset 0xfd62.0x7
0d10b6  jmpr cc_UC,0x0d10ba
0d10b8  LAB_0d10b8: bclr 0xfd62.0x7
0d10ba  LAB_0d10ba: bmov 0xfd64.0x5,0xfd1e.0x4
0d10be  mov r4,0xc946
0d10c2  shr r4,#0x3
0d10c4  and r4,#0x1
0d10c6  cmp r4,#0x0
0d10c8  bmovn 0xff10.0x6,0xff10.0x3
0d10cc  bmov 0xfd64.0x6,0xff10.0x6
0d10d0  jnb 0xfd62.0x7,0x0d10dc
0d10d4  mov r9,#0x11
0d10d8  jmpr cc_UC,0x0d10dc
0d10da  LAB_0d10da: mov r9,#0x0
0d10dc  LAB_0d10dc: mov r4,#0x10
0d10e0  and r4,r9
0d10e2  shr r4,#0x4
0d10e4  mov r5,0x64c0
0d10e8  and r4,#0x1
0d10ea  shl r4,#0x4
0d10ec  mov r2,[r5]
0d10ee  and r2,#0xffef
0d10f2  or r2,r4
0d10f4  shr r4,#0x4
0d10f6  mov [r5],r2
0d10f8  cmp r4,#0x0
0d10fa  jmpr cc_EQ,0x0d113a
0d10fc  jmpr cc_UC,0x0d10fe
0d10fe  LAB_0d10fe: mov r4,0x64c0
0d1102  mov r5,[r4]
0d1104  jnb r5.0x9,0x0d1118
0d1108  jmpr cc_UC,0x0d110a
0d110a  LAB_0d110a: mov r4,#0xf
0d110c  and r4,r9
0d110e  cmp r4,#0x0
0d1110  jmpr cc_NE,0x0d1118
0d1112  jmpr cc_UC,0x0d1114
0d1114  LAB_0d1114: movb RL4,#0x0
0d1116  jmpr cc_UC,0x0d1136
0d1118  LAB_0d1118: mov r4,#0x1
0d111a  mov [-r0],r4
0d111c  mov r12,#0x2a
0d1120  mov r13,r9
0d1122  movbz r14,0x1738
0d1126  movbz r15,0x178e
0d112a  calls 0x0ae28c
0d112e  add r0,#0x2
0d1130  movb RL4,#0x0
0d1132  bmov r4.0x0,0xff10.0x6
0d1136  LAB_0d1136: movbs r4,RL4
0d1138  jmpr cc_UC,0x0d1146
0d113a  LAB_0d113a: mov r4,0x64c0
0d113e  mov r5,[r4]
0d1140  shr r5,#0x8
0d1142  and r5,#0x1
0d1144  mov r4,r5
0d1146  LAB_0d1146: cmp r4,#0x0
0d1148  bmovn 0xff10.0x6,0xff10.0x3
0d114c  bmov 0xfd60.0xf,0xff10.0x6
0d1150  mov r4,0x64c0
0d1154  mov r5,[r4]
0d1156  shr r5,#0x4
0d1158  and r5,#0x1
0d115a  cmp r5,#0x0
0d115c  bmovn 0xff10.0x6,0xff10.0x3
0d1160  bmov 0xfd62.0x5,0xff10.0x6
0d1164  mov r5,[r4]
0d1166  and r5,#0xf
0d116a  movb 0xe2de,RL5
0d116e  mov r6,[r0+]
0d1170  mov r9,[r0+]
0d1172  ret
*/
