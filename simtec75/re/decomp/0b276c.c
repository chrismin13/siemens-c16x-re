// can_rx_esp_torque_req @ 0b276c  (466 bytes)

/* CAN2 obj 1 (0xCEDC..0xCEE0, ID unknown): decodes alive/checksum, flags FD38.6-9, 12-bit torque
   *8-0x1900 (0.25 Nm/bit, -200 Nm) into 0xD158/5A/5C/5E */

void can_rx_esp_torque_req(void)

{
  ushort uVar1;
  ushort uVar2;
  byte bVar3;
  ushort uVar4;
  
  if ((v_flt_active_50 & 0x40) != 0) {
    return;
  }
  DAT_00fdb2 = (ushort)v_can2_rx1;
  uVar4 = (ushort)(v_can2_rx1 >> 7);
  uVar2 = v_drv_misc_flags & 0xfffe | uVar4;
  DAT_00d168 = CONCAT11(DAT_00cedd,DAT_00cede);
  DAT_00d174 = DAT_00d168 & 0xfff;
  bVar3 = v_can2_rx1 & 3;
  if (DAT_00c7b0 == '\x03') {
    DAT_00c7b0 = 0;
  }
  else {
    DAT_00c7b0 = DAT_00c7b0 + 1;
  }
  if (bVar3 == DAT_00c7b0) {
    if ((DAT_00c7b3 != 0) && (DAT_00c7b3 = DAT_00c7b3 + 1, 9 < DAT_00c7b3)) {
      DAT_00c7b3 = 0;
      DAT_00c7b2 = 0;
    }
  }
  else {
    DAT_00c7b0 = bVar3;
    if ((v_can_flags & 0x2000) != 0) {
      DAT_00c7b2 = DAT_00c7b2 + 1;
      DAT_00c7b3 = DAT_00c7b3 + 1;
      if (2 < DAT_00c7b2) {
        DAT_00c7b2 = 0;
        DAT_00c7b3 = 0;
        v_esp_msg_error = '\x01';
      }
    }
  }
  uVar1 = v_can_rx_flags | 0x3c0;
  if (v_esp_msg_error == '\0') {
    if (-CONCAT11(DAT_00cedf,DAT_00cee0) != DAT_00c7b0 + DAT_00d168) {
      if ((v_can_flags & 0x2000) != 0) {
        DAT_00c7b1 = DAT_00c7b1 + 1;
      }
      if (9 < DAT_00c7b1) {
        v_esp_msg_error = '\x02';
        DAT_00c7b1 = 0;
      }
      goto LAB_0b2854;
    }
    if (uVar4 != 0) goto LAB_0b2854;
    DAT_00fdb2 = (ushort)DAT_00cedd;
    if ((DAT_00cedd & 0x80) == 0) {
      v_can_rx_flags = uVar1 & 0xfcff;
      if ((DAT_00cedd & 0x40) == 0) {
        v_can_rx_flags = uVar1 & 0xfc7f;
      }
      else if ((DAT_00cedd & 0x20) == 0) {
        if ((DAT_00cedd & 0x10) != 0) {
          v_can_rx_flags = uVar1 & 0xfc7f;
        }
        goto LAB_0b2894;
      }
      v_can_rx_flags = v_can_rx_flags & 0xffbf;
      goto LAB_0b2894;
    }
    v_can_rx_flags = uVar1 & 0xff3f;
    if ((DAT_00cedd & 0x20) != 0) {
      v_can_rx_flags = uVar1 & 0xfe3f;
      goto LAB_0b2894;
    }
    if ((DAT_00cedd & 0x10) == 0) goto LAB_0b2894;
  }
  else {
LAB_0b2854:
    v_can_rx_flags = uVar1 & 0xfe3f;
  }
  v_can_rx_flags = v_can_rx_flags & 0xfdff;
LAB_0b2894:
  if ((v_can_rx_flags & 0x40) == 0) {
    v_esp_tq_red_fast = 0x7fff;
  }
  else {
    v_esp_tq_red_fast = DAT_00d174 * 8 + -0x1900;
  }
  if ((v_can_rx_flags & 0x80) == 0) {
    v_esp_tq_red_slow = 0x7fff;
  }
  else {
    v_esp_tq_red_slow = DAT_00d174 * 8 + -0x1900;
  }
  if ((v_can_rx_flags & 0x100) == 0) {
    v_esp_tq_inc_fast = 0;
  }
  else {
    v_esp_tq_inc_fast = DAT_00d174 * 8 + -0x1900;
  }
  if ((v_can_rx_flags & 0x200) == 0) {
    v_esp_tq_inc_slow = 0;
  }
  else {
    v_esp_tq_inc_slow = DAT_00d174 * 8 + -0x1900;
  }
  if (((v_can_rx_flags & 0x40) == 0) && ((v_can_rx_flags & 0x80) == 0)) {
    v_drv_misc_flags = uVar2 | 0x20;
  }
  else {
    if ((v_drv_misc_flags & 0x20) != 0) {
      v_esp_tq_red_min = 0x7fff;
      uVar2 = v_drv_misc_flags & 0xffde | uVar4;
    }
    v_drv_misc_flags = uVar2;
    if (v_esp_tq_red_fast < v_esp_tq_red_min) {
      v_esp_tq_red_min = v_esp_tq_red_fast;
    }
    if (v_esp_tq_red_slow < v_esp_tq_red_min) {
      v_esp_tq_red_min = v_esp_tq_red_slow;
    }
  }
  DAT_00d166 = CONCAT11(DAT_00cedf,DAT_00cee0);
  return;
}


/* ---- disassembly ----
0b276c  sub r0,#0x2
0b276e  jnb 0xfda8.0x6,0x0b2776
0b2772  jmpa cc_UC,0x0b293a
0b2776  LAB_0b2776: movbz r12,0xcedc
0b277a  mov 0xfdb2,r12
0b277e  caseD_f7: bmov 0xfd3a.0x0,0xfdb2.0x7
0b2782  movb RL1,0xcedd
0b2786  movb 0xd169,RL1
0b278a  movb RL2,0xcede
0b278e  movb 0xd168,RL2
0b2792  mov r12,0xd168
0b2796  and r12,#0xfff
0b279a  mov 0xd174,r12
0b279e  movbz r13,0xcedf
0b27a2  shl r13,#0x8
0b27a4  movbz r14,0xcee0
0b27a8  or r13,r14
0b27aa  mov 0xd166,r13
0b27ae  movb RL3,0xcedc
0b27b2  andb RL3,#0x3
0b27b4  movb [r0],RL3
0b27b6  movb RL4,0xc7b0
0b27ba  cmpb RL4,#0x3
0b27bc  jmpr cc_NE,0x0b27c4
0b27be  movb 0xc7b0,0xff1c
0b27c2  jmpr cc_UC,0x0b27c8
0b27c4  LAB_0b27c4: subb 0xc7b0,0xff1e
0b27c8  LAB_0b27c8: movb RL1,[r0]
0b27ca  cmpb RL1,0xc7b0
0b27ce  jmpr cc_NE,0x0b27ee
0b27d0  movb RL2,0xc7b3
0b27d4  jmpr cc_EQ,0x0b2814
0b27d6  subb 0xc7b3,0xff1e
0b27da  movb RL2,0xc7b3
0b27de  cmpb RL2,#0xa
0b27e2  jmpr cc_C,0x0b2814
0b27e4  movb 0xc7b3,0xff1c
0b27e8  movb 0xc7b2,0xff1c
0b27ec  jmpr cc_UC,0x0b2814
0b27ee  LAB_0b27ee: jnb 0xfd36.0xd,0x0b2810
0b27f2  subb 0xc7b2,0xff1e
0b27f6  subb 0xc7b3,0xff1e
0b27fa  movb RL1,0xc7b2
0b27fe  cmpb RL1,#0x3
0b2800  jmpr cc_C,0x0b2810
0b2802  movb 0xc7b2,0xff1c
0b2806  movb 0xc7b3,0xff1c
0b280a  movb RL1,#0x1
0b280c  movb 0xc7af,RL1
0b2810  LAB_0b2810: movb 0xc7b0,[r0]
0b2814  LAB_0b2814: bset 0xfd38.0x6
0b2816  bset 0xfd38.0x7
0b2818  bset 0xfd38.0x8
0b281a  bset 0xfd38.0x9
0b281c  movb RL1,0xc7af
0b2820  jmpr cc_NE,0x0b2854
0b2822  movbz r12,0xc7b0
0b2826  add r12,0xd168
0b282a  neg r12
0b282c  cmp r12,0xd166
0b2830  jmpr cc_EQ,0x0b2850
0b2832  jnb 0xfd36.0xd,0x0b283a
0b2836  subb 0xc7b1,0xff1e
0b283a  LAB_0b283a: movb RL1,0xc7b1
0b283e  cmpb RL1,#0xa
0b2842  jmpr cc_C,0x0b2854
0b2844  movb RL2,#0x2
0b2846  movb 0xc7af,RL2
0b284a  movb 0xc7b1,0xff1c
0b284e  jmpr cc_UC,0x0b2854
0b2850  LAB_0b2850: jnb 0xfd3a.0x0,0x0b285c
0b2854  LAB_0b2854: bclr 0xfd38.0x6
0b2856  bclr 0xfd38.0x7
0b2858  bclr 0xfd38.0x8
0b285a  jmpr cc_UC,0x0b2878
0b285c  LAB_0b285c: movbz r12,0xcedd
0b2860  mov 0xfdb2,r12
0b2864  jnb 0xfdb2.0x7,0x0b287c
0b2868  bclr 0xfd38.0x7
0b286a  bclr 0xfd38.0x6
0b286c  jnb 0xfdb2.0x5,0x0b2874
0b2870  bclr 0xfd38.0x8
0b2872  jmpr cc_UC,0x0b2894
0b2874  LAB_0b2874: jnb 0xfdb2.0x4,0x0b2894
0b2878  LAB_0b2878: bclr 0xfd38.0x9
0b287a  jmpr cc_UC,0x0b2894
0b287c  LAB_0b287c: bclr 0xfd38.0x9
0b287e  bclr 0xfd38.0x8
0b2880  jnb 0xfdb2.0x6,0x0b2890
0b2884  jb 0xfdb2.0x5,0x0b2892
0b2888  jnb 0xfdb2.0x4,0x0b2894
0b288c  bclr 0xfd38.0x7
0b288e  jmpr cc_UC,0x0b2894
0b2890  LAB_0b2890: bclr 0xfd38.0x7
0b2892  LAB_0b2892: bclr 0xfd38.0x6
0b2894  LAB_0b2894: jnb 0xfd38.0x6,0x0b28a8
0b2898  mov r12,0xd174
0b289c  shl r12,#0x3
0b289e  sub r12,#0x1900
0b28a2  mov 0xd158,r12
0b28a6  jmpr cc_UC,0x0b28b0
0b28a8  LAB_0b28a8: mov r12,#0x7fff
0b28ac  mov 0xd158,r12
0b28b0  LAB_0b28b0: jnb 0xfd38.0x7,0x0b28c4
0b28b4  mov r12,0xd174
0b28b8  shl r12,#0x3
0b28ba  sub r12,#0x1900
0b28be  mov 0xd15a,r12
0b28c2  jmpr cc_UC,0x0b28cc
0b28c4  LAB_0b28c4: mov r12,#0x7fff
0b28c8  mov 0xd15a,r12
0b28cc  LAB_0b28cc: jnb 0xfd38.0x8,0x0b28e0
0b28d0  mov r12,0xd174
0b28d4  shl r12,#0x3
0b28d6  sub r12,#0x1900
0b28da  mov 0xd15c,r12
0b28de  jmpr cc_UC,0x0b28e4
0b28e0  LAB_0b28e0: mov 0xd15c,0xff1c
0b28e4  LAB_0b28e4: jnb 0xfd38.0x9,0x0b28f8
0b28e8  mov r12,0xd174
0b28ec  shl r12,#0x3
0b28ee  sub r12,#0x1900
0b28f2  mov 0xd15e,r12
0b28f6  jmpr cc_UC,0x0b28fc
0b28f8  LAB_0b28f8: mov 0xd15e,0xff1c
0b28fc  LAB_0b28fc: jb 0xfd38.0x6,0x0b2904
0b2900  jnb 0xfd38.0x7,0x0b2938
0b2904  LAB_0b2904: jnb 0xfd3a.0x5,0x0b2912
0b2908  mov r12,#0x7fff
0b290c  mov 0xd172,r12
0b2910  bclr 0xfd3a.0x5
0b2912  LAB_0b2912: mov r12,0xd172
0b2916  cmp r12,0xd158
0b291a  jmpr cc_SLE,0x0b2924
0b291c  mov r13,0xd158
0b2920  mov 0xd172,r13
0b2924  LAB_0b2924: mov r12,0xd172
0b2928  cmp r12,0xd15a
0b292c  jmpr cc_SLE,0x0b293a
0b292e  mov r13,0xd15a
0b2932  mov 0xd172,r13
0b2936  jmpr cc_UC,0x0b293a
0b2938  LAB_0b2938: bset 0xfd3a.0x5
0b293a  LAB_0b293a: add r0,#0x2
0b293c  rets
*/
