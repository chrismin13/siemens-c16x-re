// sens_ect_substitute_model @ 0cf76e  (210 bytes)

/* called by 0cf418 case 0 (500 ms): models coolant warmup/cooldown substitute 0xCB56 every 20 calls
   (10 s) via air-mass map 0x92122 up to 70398 (110 C) with start/overrun timers 7076c/7076e/70770
    */

void sens_ect_substitute_model(void)

{
  bool bVar1;
  undefined1 uVar2;
  byte bVar3;
  
  bVar3 = v_ect_sub;
  if ((v_eng_flags & 1) != 0) {
    return;
  }
  if ((v_eng_flags & 2) != 0) {
    return;
  }
  DAT_00e478 = DAT_00e478 + 1;
  if ((v_eng_flags & 0x20) != 0) {
    DAT_00e472 = 0;
    DAT_00e474 = 0;
    if (DAT_00e476 < c_ect_sub_fc_delay) {
      DAT_00e472 = 0;
      DAT_00e474 = 0;
      DAT_00e476 = DAT_00e476 + 1;
      return;
    }
    if (DAT_00e478 < 0x14) {
      DAT_00e472 = 0;
      DAT_00e474 = 0;
      return;
    }
    DAT_00e478 = 0;
    uVar2 = lib_map1d_u8_x16(0xa122,v_air_flow_ref);
    v_ect_sub = lib_sub_sat_u8(bVar3,uVar2);
    if (v_ect_sub < v_ect_start) {
      v_ect_sub = v_ect_start;
      return;
    }
    return;
  }
  DAT_00e476 = 0;
  if ((v_eng_flags & 4) == 0) {
    DAT_00e472 = 0;
    DAT_00e474 = 0;
  }
  else if (DAT_00e472 < c_ect_sub_delay_a) {
    DAT_00e472 = DAT_00e472 + 1;
  }
  else if (DAT_00e474 < c_ect_sub_delay_b) {
    DAT_00e474 = DAT_00e474 + 1;
    bVar1 = false;
    goto LAB_0cf806;
  }
  bVar1 = true;
LAB_0cf806:
  if ((bVar1) && (0x13 < DAT_00e478)) {
    DAT_00e478 = 0;
    uVar2 = lib_map1d_u8_x16(0xa122,v_air_flow_ref);
    bVar3 = lib_add_sat_u8(bVar3,uVar2);
    v_ect_sub = c_ect_sub_max;
    if (bVar3 <= c_ect_sub_max) {
      v_ect_sub = bVar3;
    }
  }
  return;
}


/* ---- disassembly ----
0cf76e  mov [-r0],r6
0cf770  jb 0xfdbe.0x0,0x0cf83c
0cf774  jb 0xfdbe.0x1,0x0cf83c
0cf778  movb RL6,0xcb56
0cf77c  sub 0xe478,0xff1e
0cf780  jnb 0xfdbe.0x5,0x0cf7d2
0cf784  mov 0xe472,0xff1c
0cf788  mov 0xe474,0xff1c
0cf78c  mov r12,0xe476
0cf790  cmp r12,0x770
0cf794  jmpr cc_NC,0x0cf79e
0cf796  sub 0xe476,0xff1e
0cf79a  jmpa cc_UC,0x0cf838
0cf79e  LAB_0cf79e: mov r12,0xe478
0cf7a2  cmp r12,#0x14
0cf7a6  jmpa cc_C,0x0cf838
0cf7aa  mov 0xe478,0xff1c
0cf7ae  mov r12,#0xa122
0cf7b2  mov r13,0xd6e4
0cf7b6  calls 0x0a3524
0cf7ba  movbz r13,RL4
0cf7bc  movbz r12,RL6
0cf7be  calls 0x0a4e94
0cf7c2  movb RL6,RL4
0cf7c4  cmpb RL6,0xcb57
0cf7c8  jmpa cc_NC,0x0cf838
0cf7cc  movb RL6,0xcb57
0cf7d0  jmpr cc_UC,0x0cf838
0cf7d2  LAB_0cf7d2: mov 0xe476,0xff1c
0cf7d6  jnb 0xfdbe.0x2,0x0cf7fc
0cf7da  mov r12,0xe472
0cf7de  cmp r12,0x76c
0cf7e2  jmpr cc_NC,0x0cf7ea
0cf7e4  sub 0xe472,0xff1e
0cf7e8  jmpr cc_UC,0x0cf804
0cf7ea  LAB_0cf7ea: mov r12,0xe474
0cf7ee  cmp r12,0x76e
0cf7f2  jmpr cc_NC,0x0cf804
0cf7f4  sub 0xe474,0xff1e
0cf7f8  bclr r12.0xf
0cf7fa  jmpr cc_UC,0x0cf806
0cf7fc  LAB_0cf7fc: mov 0xe472,0xff1c
0cf800  mov 0xe474,0xff1c
0cf804  LAB_0cf804: bset r12.0xf
0cf806  LAB_0cf806: jnb r12.0xf,0x0cf838
0cf80a  mov r12,0xe478
0cf80e  cmp r12,#0x14
0cf812  jmpr cc_C,0x0cf838
0cf814  mov 0xe478,0xff1c
0cf818  mov r12,#0xa122
0cf81c  mov r13,0xd6e4
0cf820  calls 0x0a3524
0cf824  movbz r13,RL4
0cf826  movbz r12,RL6
0cf828  calls 0x0a42ce
0cf82c  movb RL6,RL4
0cf82e  cmpb RL6,0x398
0cf832  jmpr cc_ULE,0x0cf838
0cf834  movb RL6,0x398
0cf838  LAB_0cf838: movb 0xcb56,RL6
0cf83c  LAB_0cf83c: mov r6,[r0+]
0cf83e  rets
*/
