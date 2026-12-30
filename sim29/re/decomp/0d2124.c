// cru_switch_decode @ 0d2124  (422 bytes)

/* 40 ms (1/4 phase of 0d22ca) cruise steering-wheel button decoder (0xC948 bits 0,1,2,7,14 ->
   0xE2F6: 0=none,1=SET+,2=SET-,3=RES,5=OFF,6=ON), multi-key fault 0xFD70.0, tap vs hold timers
   0xE2F8/9 (0xF1E62) */

void cru_switch_decode(void)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  ushort uVar5;
  char cVar6;
  byte bVar7;
  undefined2 uVar8;
  undefined1 uVar9;
  
  if (DAT_0f228a == '\0') {
    uVar1 = v_can_rx_flags_b;
    if ((uVar1 & 0x80) == 0) {
      uVar1 = v_can_rx_flags_b;
      if ((uVar1 & 4) == 0) {
        uVar1 = v_can_rx_flags_b;
        if ((uVar1 & 1) == 0) {
          uVar1 = v_can_rx_flags_b;
          if ((uVar1 & 2) == 0) {
            uVar1 = v_can_rx_flags_b;
            if ((uVar1 & 0x4000) == 0) {
              v_cru_sw_cmd = 0;
            }
            else {
              v_cru_sw_cmd = 6;
            }
          }
          else {
            v_cru_sw_cmd = 1;
          }
        }
        else {
          v_cru_sw_cmd = 2;
        }
      }
      else {
        v_cru_sw_cmd = 3;
      }
    }
    else {
      v_cru_sw_cmd = 5;
    }
  }
  else {
    v_cru_sw_cmd = DAT_0f1bc2;
  }
  cVar6 = v_cru_sw_cmd;
  if (cVar6 != '\0') {
    uVar1 = v_can_rx_flags_b;
    uVar2 = v_can_rx_flags_b;
    uVar3 = v_can_rx_flags_b;
    uVar4 = v_can_rx_flags_b;
    uVar5 = v_can_rx_flags_b;
    if ((uVar1 >> 7 & 1) + (uVar2 >> 2 & 1) + (uVar3 & 1) + (uVar4 >> 1 & 1) + (uVar5 >> 0xe & 1) <
        2) {
      uVar1 = DAT_00fd70;
      DAT_00fd70 = uVar1 & 0xfffe;
      goto LAB_0d21d4;
    }
  }
  uVar1 = DAT_00fd70;
  DAT_00fd70 = uVar1 | 1;
LAB_0d21d4:
  cVar6 = v_cru_sw_cmd;
  if (cVar6 == '\x05') {
    uVar1 = DAT_00fd6e;
    DAT_00fd6e = uVar1 & 0xfdff;
    uVar1 = DAT_00fd6e;
    DAT_00fd6e = uVar1 | 0x800;
  }
  else {
    cVar6 = DAT_00e2f7;
    if ((cVar6 == '\0') && (cVar6 = v_cru_sw_cmd, cVar6 == '\x06')) {
      uVar1 = DAT_00fd6e;
      DAT_00fd6e = uVar1 | 0x200;
      uVar1 = DAT_00fd6e;
      DAT_00fd6e = uVar1 & 0xf7ff;
    }
  }
  uVar1 = DAT_00fd70;
  if ((uVar1 & 1) == 0) {
    cVar6 = DAT_00e2f7;
    if ((cVar6 == '\0') && (cVar6 = v_cru_sw_cmd, cVar6 == '\x01')) {
      uVar1 = DAT_00fd70;
      DAT_00fd70 = uVar1 | 2;
    }
  }
  else {
    uVar1 = DAT_00fd70;
    DAT_00fd70 = uVar1 & 0xfffd;
  }
  uVar1 = DAT_00fd6e;
  if ((((uVar1 & 0x2000) == 0) && (uVar1 = DAT_00fd70, (uVar1 & 4) != 0)) &&
     (uVar1 = DAT_00fd70, (uVar1 & 2) == 0)) {
    uVar1 = DAT_00fd6e;
    DAT_00fd6e = uVar1 | 0x1000;
  }
  else {
    uVar1 = DAT_00fd6e;
    DAT_00fd6e = uVar1 & 0xefff;
  }
  uVar1 = DAT_00fd70;
  if ((uVar1 & 2) == 0) {
    uVar1 = DAT_00fd6e;
    DAT_00fd6e = uVar1 & 0xdfff;
    DAT_00e2f8 = 0;
  }
  else {
    bVar7 = DAT_00e2f8;
    if (DAT_0f1e62 < bVar7) {
      uVar1 = DAT_00fd6e;
      DAT_00fd6e = uVar1 | 0x2000;
      DAT_00e2f8 = 0;
    }
    else {
      uVar9 = DAT_00e2f8;
      uVar9 = lib_add_sat_u8(uVar9,1);
      DAT_00e2f8 = uVar9;
    }
  }
  uVar1 = DAT_00fd70;
  if ((uVar1 & 1) == 0) {
    cVar6 = DAT_00e2f7;
    if ((cVar6 == '\0') && (cVar6 = v_cru_sw_cmd, cVar6 == '\x02')) {
      uVar1 = DAT_00fd70;
      DAT_00fd70 = uVar1 | 8;
    }
  }
  else {
    uVar1 = DAT_00fd70;
    DAT_00fd70 = uVar1 & 0xfff7;
  }
  uVar1 = DAT_00fd6e;
  if ((((uVar1 & 0x8000) == 0) && (uVar1 = DAT_00fd70, (uVar1 & 0x10) != 0)) &&
     (uVar1 = DAT_00fd70, (uVar1 & 8) == 0)) {
    uVar1 = DAT_00fd6e;
    DAT_00fd6e = uVar1 | 0x4000;
  }
  else {
    uVar1 = DAT_00fd6e;
    DAT_00fd6e = uVar1 & 0xbfff;
  }
  uVar1 = DAT_00fd70;
  if ((uVar1 & 8) == 0) {
    uVar1 = DAT_00fd6e;
    DAT_00fd6e = uVar1 & 0x7fff;
    DAT_00e2f9 = 0;
  }
  else {
    bVar7 = DAT_00e2f9;
    if (DAT_0f1e62 < bVar7) {
      uVar1 = DAT_00fd6e;
      DAT_00fd6e = uVar1 | 0x8000;
      DAT_00e2f9 = 0;
    }
    else {
      uVar9 = DAT_00e2f9;
      uVar9 = lib_add_sat_u8(uVar9,1);
      DAT_00e2f9 = uVar9;
    }
  }
  cVar6 = v_cru_sw_cmd;
  if (cVar6 == '\x03') {
    uVar1 = PSW;
    PSW = uVar1 | 0x40;
  }
  else {
    uVar1 = PSW;
    PSW = uVar1 & 0xffbf;
  }
  uVar8 = DAT_00fd6e;
  uVar2 = PSW;
  uVar1 = DAT_00fd6e;
  DAT_00fd6e = uVar1 & 0xfbff | ((uVar2 & 0x40) >> 6) << 10;
  uVar9 = v_cru_sw_cmd;
  DAT_00e2f7 = uVar9;
  uVar8 = DAT_00fd70;
  uVar1 = DAT_00fd70;
  uVar2 = DAT_00fd70;
  DAT_00fd70 = uVar2 & 0xfffb | ((uVar1 & 2) >> 1) << 2;
  uVar8 = DAT_00fd70;
  uVar1 = DAT_00fd70;
  uVar2 = DAT_00fd70;
  DAT_00fd70 = uVar2 & 0xffef | ((uVar1 & 8) >> 3) << 4;
  return;
}


/* ---- disassembly ----
0d2124  movb RL4,0x228a
0d2128  cmpb RL4,#0x0
0d212a  jmpr cc_EQ,0x0d2136
0d212c  movb RL5,0x1bc2
0d2130  movb 0xe2f6,RL5
0d2134  jmpr cc_UC,0x0d218a
0d2136  LAB_0d2136: mov r4,0xc948
0d213a  jnb r4.0x7,0x0d2146
0d213e  movb RL4,#0x5
0d2140  movb 0xe2f6,RL4
0d2144  jmpr cc_UC,0x0d218a
0d2146  LAB_0d2146: mov r4,0xc948
0d214a  jnb r4.0x2,0x0d2156
0d214e  movb RL4,#0x3
0d2150  movb 0xe2f6,RL4
0d2154  jmpr cc_UC,0x0d218a
0d2156  LAB_0d2156: mov r4,0xc948
0d215a  jnb r4.0x0,0x0d2166
0d215e  movb RL4,#0x2
0d2160  movb 0xe2f6,RL4
0d2164  jmpr cc_UC,0x0d218a
0d2166  LAB_0d2166: mov r4,0xc948
0d216a  jnb r4.0x1,0x0d2176
0d216e  movb RL4,#0x1
0d2170  movb 0xe2f6,RL4
0d2174  jmpr cc_UC,0x0d218a
0d2176  LAB_0d2176: mov r4,0xc948
0d217a  jnb r4.0xe,0x0d2186
0d217e  movb RL4,#0x6
0d2180  movb 0xe2f6,RL4
0d2184  jmpr cc_UC,0x0d218a
0d2186  LAB_0d2186: movb 0xe2f6,0xff1c
0d218a  LAB_0d218a: movb RL4,0xe2f6
0d218e  cmpb RL4,#0x0
0d2190  jmpr cc_EQ,0x0d21ce
0d2192  mov r4,0xc948
0d2196  shr r4,#0x7
0d2198  and r4,#0x1
0d219a  movbz r4,RL4
0d219c  mov r5,0xc948
0d21a0  shr r5,#0x2
0d21a2  and r5,#0x1
0d21a4  movbz r5,RL5
0d21a6  add r4,r5
0d21a8  mov r5,0xc948
0d21ac  and r5,#0x1
0d21ae  movbz r5,RL5
0d21b0  add r4,r5
0d21b2  mov r5,0xc948
0d21b6  shr r5,#0x1
0d21b8  and r5,#0x1
0d21ba  movbz r5,RL5
0d21bc  add r4,r5
0d21be  mov r5,0xc948
0d21c2  shr r5,#0xe
0d21c4  and r5,#0x1
0d21c6  movbz r5,RL5
0d21c8  add r4,r5
0d21ca  cmp r4,#0x2
0d21cc  jmpr cc_SLT,0x0d21d2
0d21ce  LAB_0d21ce: bset 0xfd70.0x0
0d21d0  jmpr cc_UC,0x0d21d4
0d21d2  LAB_0d21d2: bclr 0xfd70.0x0
0d21d4  LAB_0d21d4: movb RL4,0xe2f6
0d21d8  cmpb RL4,#0x5
0d21da  jmpr cc_NE,0x0d21e2
0d21dc  bclr 0xfd6e.0x9
0d21de  bset 0xfd6e.0xb
0d21e0  jmpr cc_UC,0x0d21f6
0d21e2  LAB_0d21e2: movb RL4,0xe2f7
0d21e6  cmpb RL4,#0x0
0d21e8  jmpr cc_NE,0x0d21f6
0d21ea  movb RL5,0xe2f6
0d21ee  cmpb RL5,#0x6
0d21f0  jmpr cc_NE,0x0d21f6
0d21f2  bset 0xfd6e.0x9
0d21f4  bclr 0xfd6e.0xb
0d21f6  LAB_0d21f6: jnb 0xfd70.0x0,0x0d21fe
0d21fa  bclr 0xfd70.0x1
0d21fc  jmpr cc_UC,0x0d2210
0d21fe  LAB_0d21fe: movb RL4,0xe2f7
0d2202  cmpb RL4,#0x0
0d2204  jmpr cc_NE,0x0d2210
0d2206  movb RL5,0xe2f6
0d220a  cmpb RL5,#0x1
0d220c  jmpr cc_NE,0x0d2210
0d220e  bset 0xfd70.0x1
0d2210  LAB_0d2210: jb 0xfd6e.0xd,0x0d2220
0d2214  jnb 0xfd70.0x2,0x0d2220
0d2218  jb 0xfd70.0x1,0x0d2220
0d221c  bset 0xfd6e.0xc
0d221e  jmpr cc_UC,0x0d2222
0d2220  LAB_0d2220: bclr 0xfd6e.0xc
0d2222  LAB_0d2222: jnb 0xfd70.0x1,0x0d2248
0d2226  movb RL4,0xe2f8
0d222a  cmpb RL4,0x1e62
0d222e  jmpr cc_ULE,0x0d2238
0d2230  bset 0xfd6e.0xd
0d2232  movb 0xe2f8,0xff1c
0d2236  jmpr cc_UC,0x0d224e
0d2238  LAB_0d2238: movbz r12,0xe2f8
0d223c  mov r13,#0x1
0d223e  calls 0x09853e
0d2242  movb 0xe2f8,RL4
0d2246  jmpr cc_UC,0x0d224e
0d2248  LAB_0d2248: bclr 0xfd6e.0xd
0d224a  movb 0xe2f8,0xff1c
0d224e  LAB_0d224e: jnb 0xfd70.0x0,0x0d2256
0d2252  bclr 0xfd70.0x3
0d2254  jmpr cc_UC,0x0d2268
0d2256  LAB_0d2256: movb RL4,0xe2f7
0d225a  cmpb RL4,#0x0
0d225c  jmpr cc_NE,0x0d2268
0d225e  movb RL5,0xe2f6
0d2262  cmpb RL5,#0x2
0d2264  jmpr cc_NE,0x0d2268
0d2266  bset 0xfd70.0x3
0d2268  LAB_0d2268: jb 0xfd6e.0xf,0x0d2278
0d226c  jnb 0xfd70.0x4,0x0d2278
0d2270  jb 0xfd70.0x3,0x0d2278
0d2274  bset 0xfd6e.0xe
0d2276  jmpr cc_UC,0x0d227a
0d2278  LAB_0d2278: bclr 0xfd6e.0xe
0d227a  LAB_0d227a: jnb 0xfd70.0x3,0x0d22a0
0d227e  movb RL4,0xe2f9
0d2282  cmpb RL4,0x1e62
0d2286  jmpr cc_ULE,0x0d2290
0d2288  bset 0xfd6e.0xf
0d228a  movb 0xe2f9,0xff1c
0d228e  jmpr cc_UC,0x0d22a6
0d2290  LAB_0d2290: movbz r12,0xe2f9
0d2294  mov r13,#0x1
0d2296  calls 0x09853e
0d229a  movb 0xe2f9,RL4
0d229e  jmpr cc_UC,0x0d22a6
0d22a0  LAB_0d22a0: bclr 0xfd6e.0xf
0d22a2  movb 0xe2f9,0xff1c
0d22a6  LAB_0d22a6: movb RL4,0xe2f6
0d22aa  cmpb RL4,#0x3
0d22ac  jmpr cc_NE,0x0d22b2
0d22ae  bset 0xff10.0x6
0d22b0  jmpr cc_UC,0x0d22b4
0d22b2  LAB_0d22b2: bclr 0xff10.0x6
0d22b4  LAB_0d22b4: bmov 0xfd6e.0xa,0xff10.0x6
0d22b8  movb RL4,0xe2f6
0d22bc  movb 0xe2f7,RL4
0d22c0  bmov 0xfd70.0x2,0xfd70.0x1
0d22c4  bmov 0xfd70.0x4,0xfd70.0x3
0d22c8  rets
*/
