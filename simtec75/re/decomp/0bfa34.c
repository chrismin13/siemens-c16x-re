// cam_edge_jitter_det @ 0bfa34  (426 bytes)

/* Finds out per cam whether the edges of the cam wheel give steadily different positions: this edge
   agrees with the one two edges ago (difference below 0x700F9 = 0.75 deg) but not with the one
   before (more than 0x700EA = 1.125 deg). Then +0xF2 (0xD4FE intake, 0xD632 exhaust) is 1 and stays
   so for 0x7013C = 20 more edges; a big jump against two edges ago clears it at once.
   cam_drift_corr 0bd248 reads it. It looks for an uneven wheel, not for a swinging cam */

void cam_edge_jitter_det(void)

{
  short sVar1;
  
  sVar1 = v_cam_struct_ptr;
  if (v_cam_struct_ptr == -0x2bf4) {
    if ((v_crk_flags & 0x100) == 0) {
      DAT_00c95c = lib_absdiff_u8(uRam07141e,DAT_00c961);
      if (0x9f < DAT_00c95c) {
        DAT_00c95c = 0xa0;
      }
    }
    else {
      DAT_00c95d = lib_absdiff_u8(uRam07141e,DAT_00c961);
      if (0x9f < DAT_00c95d) {
        DAT_00c95d = 0xa0;
      }
    }
    DAT_00c95e = lib_absdiff_u8(uRam07141e,DAT_00c960);
    if (0x9f < DAT_00c95e) {
      DAT_00c95e = 0xa0;
    }
    if (DAT_00c95c < (byte)c_cam_jitter_cnt_lim) {
      if ((DAT_00c95d < (byte)c_cam_jitter_cnt_lim) && (c_cam_jitter_thr < DAT_00c95e)) {
        uRam0714fe = 1;
        DAT_00c95f = c_cam_jitter_win;
      }
      else if (DAT_00c95f == '\0') {
        uRam0714fe = 0;
        DAT_00c95f = '\0';
      }
      else {
        DAT_00c95f = DAT_00c95f + -1;
      }
    }
    else {
      uRam0714fe = 0;
    }
    DAT_00c961 = DAT_00c960;
    DAT_00c960 = uRam07141e;
  }
  if (v_cam_struct_ptr == -0x2ac0) {
    if ((v_crk_flags2 & 0x40) == 0) {
      DAT_00c962 = lib_absdiff_u8(*(undefined1 *)((uint3)(sVar1 + 0x12U & 0x3fff) + 0x70000),
                                  DAT_00c967);
      if (0x9f < DAT_00c962) {
        DAT_00c962 = 0xa0;
      }
    }
    else {
      DAT_00c963 = lib_absdiff_u8(*(undefined1 *)((uint3)(sVar1 + 0x12U & 0x3fff) + 0x70000),
                                  DAT_00c967);
      if (0x9f < DAT_00c963) {
        DAT_00c963 = 0xa0;
      }
    }
    DAT_00c964 = lib_absdiff_u8(*(undefined1 *)((uint3)(sVar1 + 0x12U & 0x3fff) + 0x70000),
                                DAT_00c966);
    if (0x9f < DAT_00c964) {
      DAT_00c964 = 0xa0;
    }
    if (DAT_00c962 < (byte)c_cam_jitter_cnt_lim) {
      if ((DAT_00c963 < (byte)c_cam_jitter_cnt_lim) && (c_cam_jitter_thr < DAT_00c964)) {
        *(undefined1 *)((uint3)(sVar1 + 0xf2U & 0x3fff) + 0x70000) = 1;
        DAT_00c965 = c_cam_jitter_win;
      }
      else if (DAT_00c965 == '\0') {
        *(undefined1 *)((uint3)(sVar1 + 0xf2U & 0x3fff) + 0x70000) = 0;
        DAT_00c965 = '\0';
      }
      else {
        DAT_00c965 = DAT_00c965 + -1;
      }
    }
    else {
      *(undefined1 *)((uint3)(sVar1 + 0xf2U & 0x3fff) + 0x70000) = 0;
    }
    DAT_00c967 = DAT_00c966;
    DAT_00c966 = *(undefined1 *)((uint3)(sVar1 + 0x12U & 0x3fff) + 0x70000);
  }
  return;
}


/* ---- disassembly ----
0bfa34  mov [-r0],r8
0bfa36  mov r8,0xd676
0bfa3a  mov r12,0xd676
0bfa3e  cmp r12,#0xd40c
0bfa42  jmpa cc_NE,0x0bfb0a
0bfa46  jb 0xfd8c.0x8,0x0bfa6c
0bfa4a  movb RL1,[r8+#0x12]
0bfa4e  movbz r12,RL1
0bfa50  movbz r13,0xc961
0bfa54  calls 0x0a4e82
0bfa58  movb 0xc95c,RL4
0bfa5c  cmpb RL4,#0xa0
0bfa60  jmpr cc_C,0x0bfa8c
0bfa62  movb RL1,#0xa0
0bfa66  movb 0xc95c,RL1
0bfa6a  jmpr cc_UC,0x0bfa8c
0bfa6c  LAB_0bfa6c: movb RL1,[r8+#0x12]
0bfa70  movbz r12,RL1
0bfa72  movbz r13,0xc961
0bfa76  calls 0x0a4e82
0bfa7a  movb 0xc95d,RL4
0bfa7e  cmpb RL4,#0xa0
0bfa82  jmpr cc_C,0x0bfa8c
0bfa84  movb RL1,#0xa0
0bfa88  movb 0xc95d,RL1
0bfa8c  LAB_0bfa8c: movb RL1,[r8+#0x12]
0bfa90  movbz r12,RL1
0bfa92  movbz r13,0xc960
0bfa96  calls 0x0a4e82
0bfa9a  movb 0xc95e,RL4
0bfa9e  cmpb RL4,#0xa0
0bfaa2  jmpr cc_C,0x0bfaac
0bfaa4  movb RL1,#0xa0
0bfaa8  movb 0xc95e,RL1
0bfaac  LAB_0bfaac: movb RL1,0xc95c
0bfab0  cmpb RL1,0xf9
0bfab4  jmpr cc_NC,0x0bfaf4
0bfab6  movb RL2,0xc95d
0bfaba  cmpb RL2,0xf9
0bfabe  jmpr cc_NC,0x0bfada
0bfac0  movb RL3,0xc95e
0bfac4  cmpb RL3,0xea
0bfac8  jmpr cc_ULE,0x0bfada
0bfaca  movb RL4,#0x1
0bfacc  movb [r8+#0xf2],RL4
0bfad0  movb RL1,0x13c
0bfad4  movb 0xc95f,RL1
0bfad8  jmpr cc_UC,0x0bfafa
0bfada  LAB_0bfada: movb RL1,0xc95f
0bfade  cmpb RL1,#0x0
0bfae0  jmpr cc_ULE,0x0bfae8
0bfae2  addb 0xc95f,0xff1e
0bfae6  jmpr cc_UC,0x0bfafa
0bfae8  LAB_0bfae8: movb RL1,#0x0
0bfaea  movb [r8+#0xf2],RL1
0bfaee  movb 0xc95f,0xff1c
0bfaf2  jmpr cc_UC,0x0bfafa
0bfaf4  LAB_0bfaf4: movb RL1,#0x0
0bfaf6  movb [r8+#0xf2],RL1
0bfafa  LAB_0bfafa: movb RL1,0xc960
0bfafe  movb 0xc961,RL1
0bfb02  movb RL2,[r8+#0x12]
0bfb06  movb 0xc960,RL2
0bfb0a  LAB_0bfb0a: mov r12,0xd676
0bfb0e  cmp r12,#0xd540
0bfb12  jmpa cc_NE,0x0bfbda
0bfb16  jb 0xfd8e.0x6,0x0bfb3c
0bfb1a  movb RL1,[r8+#0x12]
0bfb1e  movbz r12,RL1
0bfb20  movbz r13,0xc967
0bfb24  calls 0x0a4e82
0bfb28  movb 0xc962,RL4
0bfb2c  cmpb RL4,#0xa0
0bfb30  jmpr cc_C,0x0bfb5c
0bfb32  movb RL1,#0xa0
0bfb36  movb 0xc962,RL1
0bfb3a  jmpr cc_UC,0x0bfb5c
0bfb3c  LAB_0bfb3c: movb RL1,[r8+#0x12]
0bfb40  movbz r12,RL1
0bfb42  movbz r13,0xc967
0bfb46  calls 0x0a4e82
0bfb4a  movb 0xc963,RL4
0bfb4e  cmpb RL4,#0xa0
0bfb52  jmpr cc_C,0x0bfb5c
0bfb54  movb RL1,#0xa0
0bfb58  movb 0xc963,RL1
0bfb5c  LAB_0bfb5c: movb RL1,[r8+#0x12]
0bfb60  movbz r12,RL1
0bfb62  movbz r13,0xc966
0bfb66  calls 0x0a4e82
0bfb6a  movb 0xc964,RL4
0bfb6e  cmpb RL4,#0xa0
0bfb72  jmpr cc_C,0x0bfb7c
0bfb74  movb RL1,#0xa0
0bfb78  movb 0xc964,RL1
0bfb7c  LAB_0bfb7c: movb RL1,0xc962
0bfb80  cmpb RL1,0xf9
0bfb84  jmpr cc_NC,0x0bfbc4
0bfb86  movb RL2,0xc963
0bfb8a  cmpb RL2,0xf9
0bfb8e  jmpr cc_NC,0x0bfbaa
0bfb90  movb RL3,0xc964
0bfb94  cmpb RL3,0xea
0bfb98  jmpr cc_ULE,0x0bfbaa
0bfb9a  movb RL4,#0x1
0bfb9c  movb [r8+#0xf2],RL4
0bfba0  movb RL1,0x13c
0bfba4  movb 0xc965,RL1
0bfba8  jmpr cc_UC,0x0bfbca
0bfbaa  LAB_0bfbaa: movb RL1,0xc965
0bfbae  cmpb RL1,#0x0
0bfbb0  jmpr cc_ULE,0x0bfbb8
0bfbb2  addb 0xc965,0xff1e
0bfbb6  jmpr cc_UC,0x0bfbca
0bfbb8  LAB_0bfbb8: movb RL1,#0x0
0bfbba  movb [r8+#0xf2],RL1
0bfbbe  movb 0xc965,0xff1c
0bfbc2  jmpr cc_UC,0x0bfbca
0bfbc4  LAB_0bfbc4: movb RL1,#0x0
0bfbc6  movb [r8+#0xf2],RL1
0bfbca  LAB_0bfbca: movb RL1,0xc966
0bfbce  movb 0xc967,RL1
0bfbd2  movb RL2,[r8+#0x12]
0bfbd6  movb 0xc966,RL2
0bfbda  LAB_0bfbda: mov r8,[r0+]
0bfbdc  rets
*/
