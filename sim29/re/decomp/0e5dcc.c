// crk_capture_init @ 0e5dcc  (240 bytes)

/* Crank/cam capture HW init: clears sync/tooth flags 0xFDD4/0xFDA6/0xFDA8, triggers TRAP #0x60
   (0x000180) to reset angle ISR, configures T0/T6/T7/CC15/cam capture (S75 0942c8) */

void crk_capture_init(void)

{
  ushort uVar1;
  
  uVar1 = v_crk_sync_flags;
  v_crk_sync_flags = uVar1 & 0xffdf;
  uVar1 = v_crk_sync_flags;
  v_crk_sync_flags = uVar1 & 0xffbf;
  uVar1 = v_crk_sync_flags;
  v_crk_sync_flags = uVar1 & 0xfbff;
  uVar1 = v_crk_sync_flags;
  v_crk_sync_flags = uVar1 & 0xff7f;
  uVar1 = v_crk_sync_flags;
  v_crk_sync_flags = uVar1 & 0xfeff;
  uVar1 = v_crk_sync_flags;
  v_crk_sync_flags = uVar1 & 0xfdff;
  uVar1 = v_cam_crk_flags;
  v_cam_crk_flags = uVar1 & 0x7fff;
  DAT_00f56b = 0;
  uVar1 = v_cam_crk_flags;
  v_cam_crk_flags = uVar1 & 0xf7ff;
  uVar1 = v_cam_crk_flags;
  v_cam_crk_flags = uVar1 & 0xfdff;
  uVar1 = DAT_00fda8;
  DAT_00fda8 = uVar1 & 0xfffb;
  DAT_00f56f = 0;
  DAT_00f572 = 0;
  uVar1 = DAT_00fda8;
  DAT_00fda8 = uVar1 & 0xfffe;
  FUN_000180();
  uVar1 = v_crk_sync_flags;
  v_crk_sync_flags = uVar1 & 0xfffe;
  uVar1 = v_crk_sync_flags;
  v_crk_sync_flags = uVar1 & 0xdfff;
  uVar1 = v_crk_sync_flags;
  v_crk_sync_flags = uVar1 & 0xfffb;
  uVar1 = v_crk_sync_flags;
  v_crk_sync_flags = uVar1 | 0x10;
  DAT_00f996 = 9;
  DAT_00f988 = DAT_0f1e0e;
  uVar1 = v_cam_crk_flags;
  if ((uVar1 & 0x400) == 0) {
    DAT_00fce4 = 0xfe9e;
    DAT_00fce6 = 0xd50a;
    PECC1 = 0xff;
    T4 = 0xffff;
    T4CON = 0x83;
    T4IC = 0x79;
    DAT_00fcf8 = 0xf996;
    DAT_00fcfa = 0xfe44;
    PECC6 = 0xff;
    uVar1 = P2;
    P2 = uVar1 & 0x3fff;
    uVar1 = CCM3;
    CCM3 = uVar1 & 0xfff | 0xa000;
    CC15IC = 0x7e;
    DAT_00fcfc = 0xd50a;
    DAT_00fcfe = 0xd508;
    PECC7 = 0xff;
    CRIC = 0x7f;
    uVar1 = CCM6;
    CCM6 = uVar1 & 0xfffa | 0xf;
    CC24 = 0x8001;
    S0EIC = 0x72;
  }
  T5CON = 0xa000;
  T5 = 0;
  T5IC = 0x76;
  T6CON = 0x84;
  T6IC = 0x71;
  uVar1 = CCM5;
  CCM5 = uVar1 & 0xf0ff | 0xb00;
  S0TIC = 0x6d;
  uVar1 = T01CON;
  T01CON = uVar1 & 0xfff5 | 0x4f;
  T0 = 0x8000;
  T0IC = 5;
  uVar1 = T78CON;
  T78CON = uVar1 & 0xfff5 | 0x4f;
  T0 = 0x8000;
  CC1IC = 6;
  uVar1 = T78CON;
  T78CON = uVar1 | 0x40;
  uVar1 = v_cam_crk_flags;
  v_cam_crk_flags = uVar1 & 0xfff7;
  uVar1 = CCM7;
  CCM7 = uVar1 & 0xff4f | 0xf0;
  CC6IC = 0x6c;
  return;
}


/* ---- disassembly ----
0e5dcc  bclr 0xfdd4.0x5
0e5dce  bclr 0xfdd4.0x6
0e5dd0  bclr 0xfdd4.0xa
0e5dd2  bclr 0xfdd4.0x7
0e5dd4  bclr 0xfdd4.0x8
0e5dd6  bclr 0xfdd4.0x9
0e5dd8  bclr 0xfda6.0xf
0e5dda  movb 0xf56b,0xff1c
0e5dde  bclr 0xfda6.0xb
0e5de0  bclr 0xfda6.0x9
0e5de2  bclr 0xfda8.0x2
0e5de4  movb 0xf56f,0xff1c
0e5de8  movb 0xf572,0xff1c
0e5dec  bclr 0xfda8.0x0
0e5dee  trap #0x000180
0e5df0  bclr 0xfdd4.0x0
0e5df2  bclr 0xfdd4.0xd
0e5df4  bclr 0xfdd4.0x2
0e5df6  bset 0xfdd4.0x4
0e5df8  mov r4,#0x9
0e5dfa  mov 0xf996,r4
0e5dfe  mov r5,0x1e0e
0e5e02  mov 0xf988,r5
0e5e06  jb 0xfda6.0xa,0x0e5e72
0e5e0a  mov r2,#0xfe9e
0e5e0e  mov 0xfce4,r2
0e5e12  mov r2,#0xd50a
0e5e16  mov 0xfce6,r2
0e5e1a  mov 0xfec2,#0xff
0e5e1e  mov 0xfe44,0xff1e
0e5e22  mov 0xff44,#0x83
0e5e26  mov 0xff64,#0x79
0e5e2a  mov r3,#0xf996
0e5e2e  mov 0xfcf8,r3
0e5e32  mov r1,#0xfe44
0e5e36  mov 0xfcfa,r1
0e5e3a  mov 0xfecc,#0xff
0e5e3e  extr #0x1
0e5e40  bfldh 0xffc0,#0xc0,#0x0
0e5e44  bfldh 0xff58,#0xf0,#0xa0
0e5e48  mov 0xff96,#0x7e
0e5e4c  mov r1,#0xd50a
0e5e50  mov 0xfcfc,r1
0e5e54  mov r2,#0xd508
0e5e58  mov 0xfcfe,r2
0e5e5c  mov 0xfece,#0xff
0e5e60  mov 0xff6a,#0x7f
0e5e64  bfldl 0xff26,#0x5,#0xf
0e5e68  mov 0xfe70,#0x8001
0e5e6c  extr #0x1
0e5e6e  mov 0xff70,#0x72
0e5e72  LAB_0e5e72: mov 0xff46,#0xa000
0e5e76  mov 0xfe46,#0x0
0e5e7a  mov 0xff66,#0x76
0e5e7e  mov 0xff48,#0x84
0e5e82  mov 0xff68,#0x71
0e5e86  bfldh 0xff24,#0xf,#0xb
0e5e8a  extr #0x1
0e5e8c  mov 0xff6c,#0x6d
0e5e90  bfldl 0xff50,#0xa,#0x4f
0e5e94  mov 0xfe50,#0x8000
0e5e98  mov 0xff9c,#0x5
0e5e9c  bfldl 0xff20,#0xa,#0x4f
0e5ea0  extr #0x1
0e5ea2  mov 0xfe50,#0x8000
0e5ea6  extr #0x1
0e5ea8  mov 0xff7a,#0x6
0e5eac  bset 0xff20.0x6
0e5eae  bclr 0xfda6.0x3
0e5eb0  bfldl 0xff28,#0xb0,#0xf0
0e5eb4  extr #0x1
0e5eb6  mov 0xff84,#0x6c
0e5eba  rets
*/
