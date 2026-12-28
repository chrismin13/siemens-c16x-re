// crk_isr_t6 @ 09db0a  (332 bytes)

/* WARNING: Type propagation algorithm not settling */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Timer interrupt that stands in for a crank tooth: makes the 2 teeth missing in the gap, replaces
   one late tooth at 57/58, and gives all teeth when the engine runs on the cam signal alone. It
   writes a made-up tooth time, moves the tooth counters on and repairs them if T0 and T7 differ
   (counted in 0xCD48 and 0xCD49). If T0 stays behind a second time, or more than 2 stray edges
   came, it stops everything as loss of sync */

void crk_isr_t6(void)

{
  ushort uVar1;
  char cVar2;
  ushort uVar3;
  undefined2 in_r2;
  undefined1 *in_r3;
  
  if ((bool)((byte)((v_crk_flags2 & 4) >> 2) & (byte)((v_crk_flags2 & 4) >> 2))) {
    T6CON = T6CON & 0xffbf;
    if ((v_crk_flags2 & 0x8000) != 0) {
      v_crk_flags2 = v_crk_flags2 & 0x7fff;
      CAPREL = v_cam_tooth_period;
      T6 = v_cam_tooth_period;
      PECC4 = (ushort)v_cam_teeth_between;
      T6CON = T6CON | 0x40;
    }
  }
  else {
    if ((v_crk_flags2 & 0x800) == 0) {
      T78CON = T78CON & 0xffbf;
      T01CON = T01CON & 0xffbf;
      v_crk_flags2 = v_crk_flags2 & 0xfdff | ((S0EIC & 0x80) >> 7) << 9;
    }
    if ((v_crk_flags2 & 0x200) == 0) {
      CC15 = T1;
      if (T7 < T0) {
        v_crk_teeth_extra = v_crk_teeth_extra + '\x01';
        uVar1 = T0;
      }
      else {
        uVar1 = T0 + 1;
        if (T0 + 1 <= T7) {
          v_crk_teeth_inserted = v_crk_teeth_inserted + '\x01';
          uVar1 = T0 + 2;
        }
      }
      T0 = uVar1;
      T7 = T7 + 1;
      uVar1 = v_crk_flags2 | 0x400;
    }
    else {
      uVar1 = v_crk_flags2 & 0xfdff | 0x400;
      if ((byte)((ushort)in_r2 >> 8) < 3) {
        if (((v_crk_flags2 & 0x800) != 0) && (T0 < T7)) {
          T0 = T0 + 1;
          cVar2 = v_crk_teeth_inserted + '\x01';
          if ((v_crk_flags2 & 0x4000) == 0) {
            uVar3 = (PSW & 2) >> 1;
            uVar1 = v_crk_flags2 & 0xbdff | 0x400 | uVar3 << 0xe;
            v_crk_teeth_inserted = cVar2;
            if (uVar3 != 0) {
              in_r3 = (undefined1 *)&DAT_070016;
            }
          }
          else {
            uVar1 = v_crk_flags2 & 0xbdff | 0x400;
            if (T0 < T7) {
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
              v_seg_period_t5 = 0xffff;
              v_tooth_period_x120 = 0xffff;
              v_crk_teeth_inserted = v_crk_teeth_inserted + '\x02';
              uVar1 = v_crk_flags2 & 0xbdef | 0x400;
            }
            else if (in_r3 < (undefined1 *)((short)&DAT_07002b + 1U)) {
              in_r3 = (undefined1 *)&DAT_070016;
              v_crk_teeth_inserted = cVar2;
            }
            else {
              in_r3 = in_r3 + -0x16;
              v_crk_teeth_inserted = cVar2;
            }
          }
        }
      }
      else {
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
        v_seg_period_t5 = 0xffff;
        v_tooth_period_x120 = 0xffff;
        _v_crk_sync_err = in_r2;
        uVar1 = v_crk_flags2 & 0xfdef | 0x400;
      }
    }
    v_crk_flags2 = uVar1;
    T6 = T6 + (short)in_r3;
    if ((((ushort)in_r3 & 0x8000) == 0) && ((short)T6 < 0)) {
      T6IC = T6IC | 0x80;
    }
  }
  return;
}


/* ---- disassembly ----
09db0a  scxt 0xfe10,#0xf2c4
09db0e  bcmp 0xfd8e.0x2,0xfd8e.0x2
09db12  jmpa cc_C,0x09dc36
09db16  mov r0,r3
09db18  jb 0xfd8e.0xb,0x09db26
09db1c  bclr 0xff20.0x6
09db1e  bclr 0xff50.0x6
09db20  extr #0x1
09db22  bmov 0xfd8e.0x9,0xff70.0x7
09db26  LAB_09db26: bset 0xfd8e.0xa
09db28  jbc 0xfd8e.0x9,0x09db5a
09db2c  mov 0xfe9e,0xfe52
09db30  cmp 0xfe50,0xf050
09db34  jmpr cc_ULE,0x09db3c
09db36  subb 0xcd49,0xff1e
09db3a  jmpr cc_UC,0x09db54
09db3c  LAB_09db3c: sub 0xfe50,0xff1e
09db40  mov r1,0xfe50
09db44  nop
09db46  cmp r1,0xf050
09db4a  jmpr cc_UGT,0x09db54
09db4c  subb 0xcd48,0xff1e
09db50  sub 0xfe50,0xff1e
09db54  LAB_09db54: sub 0xf050,0xff1e
09db58  jmpr cc_UC,0x09dc24
09db5a  LAB_09db5a: cmpb RH2,#0x2
09db5c  jmpr cc_ULE,0x09dba2
09db5e  mov 0xf750,r2
09db62  extr #0x1
09db64  bfldl 0xff70,#0x0,#0xff
09db68  bfldl 0xff68,#0x0,#0xff
09db6c  atomic #0x1
09db6e  bfldl 0xff92,#0x0,#0xff
09db72  atomic #0x1
09db74  bfldl 0xff96,#0x0,#0xff
09db78  bfldl 0xff66,#0x0,#0xff
09db7c  bfldl 0xff6a,#0x0,#0xff
09db80  bclr 0xff48.0x6
09db82  bclr 0xff46.0x6
09db84  bclr 0xff50.0x6
09db86  bclr 0xff20.0x6
09db88  bclr 0xfd8c.0x6
09db8a  bset 0xfd8c.0x3
09db8c  bclr 0xfd90.0x0
09db8e  mov 0xf730,0xff1e
09db92  mov 0xf732,0xff1e
09db96  bclr 0xfd8e.0x4
09db98  mov 0xf788,0xff1e
09db9c  mov 0xf744,0xff1e
09dba0  jmpr cc_UC,0x09dc24
09dba2  LAB_09dba2: jnb 0xfd8e.0xb,0x09dc24
09dba6  cmp 0xfe50,0xf050
09dbaa  jmpr cc_NC,0x09dc24
09dbac  sub 0xfe50,0xff1e
09dbb0  subb 0xcd48,0xff1e
09dbb4  jbc 0xfd8e.0xe,0x09dbca
09dbb8  cmp 0xfe50,0xf050
09dbbc  bmov 0xfd8e.0xe,0xff10.0x1
09dbc0  jnb 0xfd8e.0xe,0x09dc24
09dbc4  mov r0,#0x16
09dbc8  jmpr cc_UC,0x09dc24
09dbca  LAB_09dbca: cmp 0xfe50,0xf050
09dbce  jmpr cc_NC,0x09dc14
09dbd0  subb 0xcd48,0xff1e
09dbd4  extr #0x1
09dbd6  bfldl 0xff70,#0x0,#0xff
09dbda  bfldl 0xff68,#0x0,#0xff
09dbde  atomic #0x1
09dbe0  bfldl 0xff92,#0x0,#0xff
09dbe4  atomic #0x1
09dbe6  bfldl 0xff96,#0x0,#0xff
09dbea  bfldl 0xff66,#0x0,#0xff
09dbee  bfldl 0xff6a,#0x0,#0xff
09dbf2  bclr 0xff48.0x6
09dbf4  bclr 0xff46.0x6
09dbf6  bclr 0xff50.0x6
09dbf8  bclr 0xff20.0x6
09dbfa  bclr 0xfd8c.0x6
09dbfc  bset 0xfd8c.0x3
09dbfe  bclr 0xfd90.0x0
09dc00  mov 0xf730,0xff1e
09dc04  mov 0xf732,0xff1e
09dc08  bclr 0xfd8e.0x4
09dc0a  mov 0xf788,0xff1e
09dc0e  mov 0xf744,0xff1e
09dc12  jmpr cc_UC,0x09dc24
09dc14  LAB_09dc14: cmp r3,#0x2c
09dc18  jmpr cc_NC,0x09dc20
09dc1a  mov r0,#0x16
09dc1e  jmpr cc_UC,0x09dc24
09dc20  LAB_09dc20: sub r0,#0x16
09dc24  LAB_09dc24: add 0xfe48,r0
09dc28  jb r0.0xf,0x09dc52
09dc2c  cmp 0xfe48,#0x0
09dc30  jmpr cc_SGE,0x09dc52
09dc32  bset 0xff68.0x7
09dc34  jmpr cc_UC,0x09dc52
09dc36  LAB_09dc36: bclr 0xff48.0x6
09dc38  jnb 0xfd8e.0xf,0x09dc52
09dc3c  bclr 0xfd8e.0xf
09dc3e  mov 0xfe4a,0xf77e
09dc42  mov 0xfe48,0xfe4a
09dc46  movbz r10,0xcd4a
09dc4a  or r10,#0x0
09dc4c  mov 0xfec8,r10
09dc50  bset 0xff48.0x6
09dc52  LAB_09dc52: pop 0xfe10
09dc54  reti
*/
