// lam_warm_ready_flags @ 0c29a0  (96 bytes)

/* CORRECTS lam_warm_ready_flags in 08_0be.tsv: sets 0xFD52.0 (idle) / 0xFD50.15 (non-idle) when
   coolant rise since start 0xCB58 (= v_ect - v_ect_start + 0x80, NOT a timer) exceeds 0x77BF8 /
   0x77BF2 (both flat 88 = -30 C rise, so always immediately true in SA58300A) */

void lam_warm_ready_flags(void)

{
  byte bVar1;
  
  if (((v_eng_flags & 1) == 0) && ((v_eng_flags & 2) == 0)) {
    if ((v_eng_flags & 4) == 0) {
      if ((v_cam_flags & 0x8000) == 0) {
        lib_axis_set_a_u8(0xda9,0x1c,v_ect_start);
        bVar1 = lib_split1d_u8(0x3bf2,0x1d);
        if (bVar1 < v_ect_rise_from_start) {
          v_cam_flags = v_cam_flags | 0x8000;
        }
      }
    }
    else if ((v_lam_oil_flags & 1) == 0) {
      lib_axis_set_a_u8(0xda9,0x1c,v_ect_start);
      bVar1 = lib_split1d_u8(0x3bf8,0x1d);
      if (bVar1 < v_ect_rise_from_start) {
        v_lam_oil_flags = v_lam_oil_flags | 1;
        return;
      }
    }
  }
  return;
}


/* ---- disassembly ----
0c29a0  jb 0xfdbe.0x0,0x0c29fe
0c29a4  jb 0xfdbe.0x1,0x0c29fe
0c29a8  jnb 0xfdbe.0x2,0x0c29d6
0c29ac  jb 0xfd52.0x0,0x0c29fe
0c29b0  mov r12,#0xda9
0c29b4  mov r13,#0x1c
0c29b8  movbz r14,0xcb57
0c29bc  calls 0x0a3002
0c29c0  mov r12,#0x3bf8
0c29c4  mov r13,#0x1d
0c29c8  calls 0x0a3168
0c29cc  cmpb RL4,0xcb58
0c29d0  jmpr cc_NC,0x0c29fe
0c29d2  bset 0xfd52.0x0
0c29d4  rets
0c29d6  LAB_0c29d6: jb 0xfd50.0xf,0x0c29fe
0c29da  mov r12,#0xda9
0c29de  mov r13,#0x1c
0c29e2  movbz r14,0xcb57
0c29e6  calls 0x0a3002
0c29ea  mov r12,#0x3bf2
0c29ee  mov r13,#0x1d
0c29f2  calls 0x0a3168
0c29f6  cmpb RL4,0xcb58
0c29fa  jmpr cc_NC,0x0c29fe
0c29fc  bset 0xfd50.0xf
0c29fe  LAB_0c29fe: rets
*/
