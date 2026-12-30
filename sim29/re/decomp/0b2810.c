// ign_cyl_angle_init @ 0b2810  (118 bytes)

/* Cold init (0dd90c): seed cyl 1-4 angles 0xE149..0xE14C = 0xF1A89 (89 = +9.75 degBTDC),
   complements 0xF52F..32, ISR angles 0xF534..37, 0xCB0C = 0x8000 */

undefined2 ign_cyl_angle_init(void)

{
  ushort uVar1;
  byte bVar2;
  undefined1 uVar3;
  undefined2 uVar4;
  ushort uVar5;
  
  DAT_00e14b = c_ign_init_angle;
  DAT_00e14a = c_ign_init_angle;
  v_ign_angle_cyl_int = c_ign_init_angle;
  DAT_00e14c = c_ign_init_angle;
  uVar5 = 0;
  do {
    bVar2 = c_ign_init_angle;
    (&v_ign_angle_comp)[uVar5] = ~c_ign_init_angle;
    bVar2 = lib_add_u8_s8_sat_u8(bVar2,(short)DAT_00f533);
    uVar3 = lib_sub_sat_u8(~bVar2,5);
    uVar4 = lib_mul_u16_shr16(uVar3,0x9999);
    uVar3 = lib_min_u16(uVar4,0x90);
    (&v_ign_angle_cyl)[uVar5] = uVar3;
    uVar5 = uVar5 + 1;
  } while ((short)uVar5 < 4);
  v_ign_eff_final = 0x8000;
  uVar4 = v_ign_flags_a;
  uVar1 = PSW;
  uVar5 = v_ign_flags_a;
  v_ign_flags_a = uVar5 & 0xdfff | ((uVar1 & 8) >> 3 ^ 1) << 0xd;
  return CONCAT11(0x80,c_ign_final_path_en);
}


/* ---- disassembly ----
0b2810  mov [-r0],r9
0b2812  mov [-r0],r6
0b2814  movb RL4,0x1a89
0b2818  movb 0xe14b,RL4
0b281c  movb 0xe14a,RL4
0b2820  movb 0xe149,RL4
0b2824  movb RL5,0x1a89
0b2828  movb 0xe14c,RL5
0b282c  mov r9,#0x0
0b282e  LAB_0b282e: movb RL6,0x1a89
0b2832  cplb RL6
0b2834  movb [r9+#0xf52f],RL6
0b2838  movb RL4,RL6
0b283a  cplb RL4
0b283c  movbz r12,RL4
0b283e  movbs r13,0xf533
0b2842  calls 0x098516
0b2846  cplb RL4
0b2848  movbz r12,RL4
0b284a  mov r13,#0x5
0b284c  calls 0x099064
0b2850  movbz r12,RL4
0b2852  mov r13,#0x9999
0b2856  calls 0x098c20
0b285a  mov r12,r4
0b285c  mov r13,#0x90
0b2860  calls 0x0989c6
0b2864  movb [r9+#0xf534],RL4
0b2868  add r9,#0x1
0b286a  cmp r9,#0x4
0b286c  jmpr cc_SLT,0x0b282e
0b286e  mov r4,#0x8000
0b2872  mov 0xcb0c,r4
0b2876  movb RL4,0x226c
0b287a  cmpb RL4,#0x0
0b287c  bmovn 0xfd38.0xd,0xff10.0x3
0b2880  mov r6,[r0+]
0b2882  mov r9,[r0+]
0b2884  rets
*/
