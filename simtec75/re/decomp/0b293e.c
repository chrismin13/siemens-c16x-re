// can_rx_wheel_speed @ 0b293e  (102 bytes)

/* picks first valid CAN wheel speed using priority offset order cal 0x75207 ([0,2,4,6]) into 0xCEE4
   -> 0xD160 */

void can_rx_wheel_speed(void)

{
  byte bVar1;
  short sVar2;
  undefined2 local_2;
  
  if ((v_flt_active_50 & 0x40) == 0) {
    v_can_rx_flags = v_can_rx_flags | 0x800;
    bVar1 = 0;
    do {
      DAT_00c7b5 = *(byte *)((uint3)(bVar1 + 0x1207) + 0x74000);
      local_2 = CONCAT11((&v_can2_rx2)[DAT_00c7b5],(&DAT_00cee5)[DAT_00c7b5]);
      if ((((&v_can2_rx2)[DAT_00c7b5] & 0x80) == 0) || ((v_can_flags & 0x2000) == 0)) {
        v_can_rx_flags = v_can_rx_flags | 0x400;
      }
      else {
        v_can_rx_flags = v_can_rx_flags & 0xfbff;
        bVar1 = bVar1 + 1;
      }
    } while (((v_can_rx_flags & 0x400) == 0) && (bVar1 < 4));
    if ((v_can_rx_flags & 0x400) == 0) {
      v_wheel_speed_raw = 0;
      DAT_00c7b5 = 8;
    }
    else {
      sVar2 = lib_abs_s16_rt(local_2 << 1);
      v_wheel_speed_raw = sVar2 >> 3;
    }
  }
  return;
}


/* ---- disassembly ----
0b293e  sub r0,#0x2
0b2940  jb 0xfda8.0x6,0x0b29a0
0b2944  bset 0xfd38.0xb
0b2946  movb RL1,#0x0
0b2948  LAB_0b2948: movbz r12,RL1
0b294a  extp 0x1d, #0x1
0b294e  movb RL2,[r12+#0x1207]
0b2952  movb 0xc7b5,RL2
0b2956  movbz r12,RL2
0b2958  movb RL3,[r12+#0xcee4]
0b295c  movb [r0+#0x1],RL3
0b2960  movbz r12,RL2
0b2962  movb RL4,[r12+#0xcee5]
0b2966  movb [r0],RL4
0b2968  mov r12,[r0]
0b296a  jnb r12.0xf,0x0b2972
0b296e  jb 0xfd36.0xd,0x0b2976
0b2972  LAB_0b2972: bset 0xfd38.0xa
0b2974  jmpr cc_UC,0x0b297a
0b2976  LAB_0b2976: bclr 0xfd38.0xa
0b2978  addb RL1,#0x1
0b297a  LAB_0b297a: jb 0xfd38.0xa,0x0b2982
0b297e  cmpb RL1,#0x4
0b2980  jmpr cc_C,0x0b2948
0b2982  LAB_0b2982: jnb 0xfd38.0xa,0x0b2996
0b2986  caseD_c3: mov r12,[r0]
0b2988  shl r12,#0x1
0b298a  calls 0x0dfe46
0b298e  ashr r4,#0x3
0b2990  mov 0xd160,r4
0b2994  jmpr cc_UC,0x0b29a0
0b2996  LAB_0b2996: mov 0xd160,0xff1c
0b299a  movb RL1,#0x8
0b299c  movb 0xc7b5,RL1
0b29a0  LAB_0b29a0: add r0,#0x2
0b29a2  rets
*/
