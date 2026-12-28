// crk_ang_count_teeth @ 09cc7c  (408 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Checks each new tooth time against the one expected from the two before (last squared / the one
   before). 0.5 to 2 times = good tooth; 2.2 to 5.5 times = the gap came before enough good teeth,
   start over with 0xF750 = 0xC0C0; anything else = start over with 0x4040; under 22 ticks = noise,
   0x8080; over 6250 ticks (33 ms) = stopped. After 7 good teeth in a row it sets 0xFD8C.10 and
   0xFD8C.4 (09cd14, 09cd16) and goes on to look for the gap (09ce14). A tooth time over 375 ticks
   (2 ms = below 500 rpm) sets the slow flag 0xFD8E.8. When the intake cam level changes it corrects
   the tooth guess 0xCD46 and sets 0xFD8C.9 (09cce4) */

void crk_ang_count_teeth(void)

{
  ushort uVar1;
  uint uVar2;
  uint uVar3;
  ushort in_r1;
  short in_r2;
  ushort in_r3;
  byte unaff_RL6;
  short unaff_r9;
  ushort uVar4;
  
  uVar1 = CC15 - unaff_r9;
  if (0x186a < uVar1) {
    S0EIC = S0EIC | 0xff;
    T6IC = T6IC | 0xff;
    __atomic(1);
    CC13IC = CC13IC | 0xff;
    __atomic(1);
    CC15IC = CC15IC | 0xff;
    T5IC = T5IC | 0xff;
    CRIC = CRIC | 0xff;
    T6CON = T6CON & 0xffbf;
    T5CON = T5CON & 0xffbf;
    T01CON = T01CON & 0xffbf;
    T78CON = T78CON & 0xffbf;
    v_crk_flags = v_crk_flags & 0xffbf | 8;
    v_crk_flags3 = v_crk_flags3 & 0xfffe;
    v_seg_time_t1 = 0xffff;
    DAT_00f732 = 0xffff;
    v_crk_flags2 = v_crk_flags2 & 0xffef;
    v_seg_period_t5 = 0xffff;
    v_tooth_period_x120 = 0xffff;
    goto LAB_09ce0a;
  }
  if (uVar1 < 0x16) {
    v_crk_flags = v_crk_flags & 0xfdff;
    v_crk_tooth_no = 0;
    CC24 = 0x1002;
    T0 = (ushort)&PTR_DAT_071001;
    S0EIC = S0EIC & 0xff7f;
    v_crk_flags2 = v_crk_flags2 | 0x1000;
    _v_crk_sync_err = 0x8080;
    T78CON = T78CON & 0xffbf | 0x40;
    goto LAB_09ce0a;
  }
  uVar2 = ((uint)in_r1 * (uint)in_r1) / (uint)in_r3;
  if (in_r3 == 0 || 0xffff < uVar2) {
LAB_09ccba:
    uVar4 = 0xffff;
  }
  else {
    DAT_00fe0f = (undefined1)uVar1;
    uVar3 = ((uint)(uVar1 >> 8) << 0x10) / (uVar2 & 0xffff);
    uVar4 = (ushort)uVar3;
    if ((short)uVar2 == 0 || 0xffff < uVar3) goto LAB_09ccba;
  }
  if ((uVar4 < 0x201) && (0x7f < uVar4)) {
    if (((v_crk_flags3 & 2) == 0) && ((bool)((byte)((P2 & 0x2000) >> 0xd) ^ unaff_RL6 & 1))) {
      v_crk_flags = v_crk_flags | 0x200;
      if ((P2 & 0x2000) == 0) {
        v_crk_tooth_no = DAT_00cd40;
      }
      else {
        v_crk_tooth_no = DAT_00cd41;
      }
    }
    if (0x77 < v_crk_tooth_no) {
      v_crk_tooth_no = 0;
    }
    v_crk_tooth_no = v_crk_tooth_no + 1;
    if (in_r2 == 1) {
      v_crk_flags = v_crk_flags | 0x410;
      v_crk_flags2 = v_crk_flags2 & 0xfeff;
      if (uVar1 < 0x178) {
        DAT_00cd45 = 0;
        v_crk_cam_gap_cnt = 0;
      }
      else {
        v_crk_flags2 = v_crk_flags2 | 0x100;
      }
    }
    CC24 = CC24 + 1;
    v_tooth_period = uVar1;
    if ((bool)((byte)((v_crk_flags & 0x10) >> 4) & (byte)((v_crk_flags & 0x10) >> 4))) {
      CC15IC = CC15IC | 0x80;
    }
  }
  else if ((uVar4 < 0x581) && (0x232 < uVar4)) {
    v_crk_flags = v_crk_flags & 0xfdff;
    v_crk_tooth_no = 0;
    CC24 = 0x1002;
    T0 = (ushort)&PTR_DAT_071001;
    S0EIC = S0EIC & 0xff7f;
    v_crk_flags2 = v_crk_flags2 | 0x1000;
    _v_crk_sync_err = 0xc0c0;
    T78CON = T78CON & 0xffbf | 0x40;
  }
  else {
    v_crk_flags = v_crk_flags & 0xfdff;
    v_crk_tooth_no = 0;
    CC24 = 0x1002;
    T0 = (ushort)&PTR_DAT_071001;
    S0EIC = S0EIC & 0xff7f;
    v_crk_flags2 = v_crk_flags2 | 0x1000;
    _v_crk_sync_err = 0x4040;
    T78CON = T78CON & 0xffbf | 0x40;
  }
LAB_09ce0a:
  if (CC24 <= T0) {
    S0EIC = S0EIC | 0x80;
  }
  return;
}


/* ---- disassembly ----
09cc7c  scxt 0xff0e,#0x0
09cc80  push 0xfe0c
09cc82  push 0xfe0e
09cc84  mov r5,0xfe9e
09cc88  sub r5,r9
09cc8a  mov r9,0xfe9e
09cc8e  cmp r5,#0x186a
09cc92  jmpa cc_UGT,0x09cdcc
09cc96  cmp r5,#0x16
09cc9a  jmpa cc_C,0x09cda4
09cc9e  mulu r1,r1
09cca0  divlu r3
09cca2  jmpr cc_V,0x09ccba
09cca4  mov r3,r1
09cca6  mov r1,0xfe0e
09ccaa  movbz 0xfe0c,RH5
09ccae  mov 0xfe0e,#0x0
09ccb2  movb 0xfe0f,RL5
09ccb6  divlu r1
09ccb8  jmpr cc_NV,0x09ccbe
09ccba  LAB_09ccba: mov 0xfe0e,0xff1e
09ccbe  LAB_09ccbe: mov r1,r5
09ccc0  mov r7,0xfe0e
09ccc4  cmp r7,#0x200
09ccc8  jmpr cc_UGT,0x09cd48
09ccca  cmp r7,#0x80
09ccce  jmpr cc_C,0x09cd48
09ccd0  shl r6,#0x1
09ccd2  bmov r6.0x0,0xffc0.0xd
09ccd6  mov 0xf77c,r5
09ccda  jb 0xfd90.0x1,0x09ccfe
09ccde  bcmp r6.0x0,r6.0x1
09cce2  jmpr cc_NN,0x09ccfe
09cce4  bset 0xfd8c.0x9
09cce6  jb r6.0x0,0x09ccf4
09ccea  movb RL0,0xcd40
09ccee  movb 0xcd46,RL0
09ccf2  jmpr cc_UC,0x09ccfe
09ccf4  LAB_09ccf4: movb RL0,0xcd41
09ccf8  movb 0xcd46,RL0
09ccfc  jmpr cc_UC,0x09ccfe
09ccfe  LAB_09ccfe: movb RL0,0xcd46
09cd02  cmpb RL0,#0x78
09cd06  jmpr cc_C,0x09cd0c
09cd08  movb 0xcd46,0xff1c
09cd0c  LAB_09cd0c: subb 0xcd46,0xff1e
09cd10  sub r2,#0x1
09cd12  jmpr cc_NE,0x09cd38
09cd14  bset 0xfd8c.0xa
09cd16  bset 0xfd8c.0x4
09cd18  mov r4,#0xce14
09cd1c  mov r8,0xfe9e
09cd20  bclr 0xfd8e.0x8
09cd22  cmp r5,#0x177
09cd26  jmpr cc_ULE,0x09cd2c
09cd28  bset 0xfd8e.0x8
09cd2a  jmpr cc_UC,0x09cd38
09cd2c  LAB_09cd2c: movb RL0,#0x0
09cd2e  movb 0xcd45,RL0
09cd32  movb RL0,#0x0
09cd34  movb 0xcd44,RL0
09cd38  LAB_09cd38: sub 0xfe70,0xff1e
09cd3c  bor 0xfd8c.0x4,0xfd8c.0x4
09cd40  jmpr cc_NC,0x09cd46
09cd42  extr #0x1
09cd44  bset 0xff96.0x7
09cd46  LAB_09cd46: jmpr cc_UC,0x09ce0a
09cd48  LAB_09cd48: cmp r7,#0x580
09cd4c  jmpr cc_UGT,0x09cd7c
09cd4e  cmp r7,#0x233
09cd52  jmpr cc_C,0x09cd7c
09cd54  bclr 0xff20.0x6
09cd56  bclr 0xfd8c.0x9
09cd58  movb 0xcd46,0xff1c
09cd5c  mov r4,#0xcbac
09cd60  mov 0xfe70,#0x1002
09cd64  extr #0x1
09cd66  mov 0xfe50,#0x1001
09cd6a  extr #0x1
09cd6c  bclr 0xff70.0x7
09cd6e  bset 0xfd8e.0xc
09cd70  mov r0,#0xc0c0
09cd74  mov 0xf750,r0
09cd78  bset 0xff20.0x6
09cd7a  jmpr cc_UC,0x09ce0a
09cd7c  LAB_09cd7c: bclr 0xff20.0x6
09cd7e  bclr 0xfd8c.0x9
09cd80  movb 0xcd46,0xff1c
09cd84  mov r4,#0xcbac
09cd88  mov 0xfe70,#0x1002
09cd8c  extr #0x1
09cd8e  mov 0xfe50,#0x1001
09cd92  extr #0x1
09cd94  bclr 0xff70.0x7
09cd96  bset 0xfd8e.0xc
09cd98  mov r0,#0x4040
09cd9c  mov 0xf750,r0
09cda0  bset 0xff20.0x6
09cda2  jmpr cc_UC,0x09ce0a
09cda4  LAB_09cda4: bclr 0xff20.0x6
09cda6  bclr 0xfd8c.0x9
09cda8  movb 0xcd46,0xff1c
09cdac  mov r4,#0xcbac
09cdb0  mov 0xfe70,#0x1002
09cdb4  extr #0x1
09cdb6  mov 0xfe50,#0x1001
09cdba  extr #0x1
09cdbc  bclr 0xff70.0x7
09cdbe  bset 0xfd8e.0xc
09cdc0  mov r0,#0x8080
09cdc4  mov 0xf750,r0
09cdc8  bset 0xff20.0x6
09cdca  jmpr cc_UC,0x09ce0a
09cdcc  LAB_09cdcc: extr #0x1
09cdce  bfldl 0xff70,#0x0,#0xff
09cdd2  bfldl 0xff68,#0x0,#0xff
09cdd6  atomic #0x1
09cdd8  bfldl 0xff92,#0x0,#0xff
09cddc  atomic #0x1
09cdde  bfldl 0xff96,#0x0,#0xff
09cde2  bfldl 0xff66,#0x0,#0xff
09cde6  bfldl 0xff6a,#0x0,#0xff
09cdea  bclr 0xff48.0x6
09cdec  bclr 0xff46.0x6
09cdee  bclr 0xff50.0x6
09cdf0  bclr 0xff20.0x6
09cdf2  bclr 0xfd8c.0x6
09cdf4  bset 0xfd8c.0x3
09cdf6  bclr 0xfd90.0x0
09cdf8  mov 0xf730,0xff1e
09cdfc  mov 0xf732,0xff1e
09ce00  bclr 0xfd8e.0x4
09ce02  mov 0xf788,0xff1e
09ce06  mov 0xf744,0xff1e
09ce0a  LAB_09ce0a: pop 0xfe0e
09ce0c  pop 0xfe0c
09ce0e  pop 0xff0e
09ce10  jmpa cc_UC,0x09dafa
*/
