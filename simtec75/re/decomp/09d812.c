// crk_ang_gap_check @ 09d812  (142 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Runs at teeth 1 and 61, the first real tooth after the gap: checks that the ECU is still in step.
   The gap must have lasted at least 2 tooth times and at most 2 stray edges may have come inside
   it; otherwise everything stops and sync is lost. It writes the result to 0xF750 every time (0 =
   all fine) */

void crk_ang_gap_check(void)

{
  short sVar1;
  undefined1 *puVar2;
  undefined2 in_r2;
  ushort unaff_r7;
  short unaff_r8;
  
  sVar1 = CC15;
  if ((v_crk_flags2 & 4) == 0) {
    _v_crk_sync_err = in_r2;
    if (((byte)((ushort)in_r2 >> 8) < 3) && (unaff_r7 <= (ushort)(CC15 - unaff_r8) >> 1)) {
      if ((byte)PECC7 < 3) {
        PECC7 = 0x212;
        puVar2 = (undefined1 *)0xf758;
      }
      else {
        PECC7 = PECC7 + -2;
        puVar2 = DAT_00fcfe + 4;
      }
      DAT_00fcfe = puVar2;
      *(short *)(puVar2 + -2) = CC15;
      *(short *)(puVar2 + -4) = sVar1;
      CC15IC = 0x7f;
      v_crk_flags2 = v_crk_flags2 | 0x1000;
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
      v_crk_flags2 = v_crk_flags2 & 0xffef;
      v_seg_period_t5 = 0xffff;
      v_tooth_period_x120 = 0xffff;
    }
  }
  FUN_09daf2();
  return;
}


/* ---- disassembly ----
09d812  jnb 0xfd8e.0x2,0x09d818
09d816  jmpr cc_UC,0x09d89c
09d818  LAB_09d818: mov 0xf750,r2
09d81c  cmpb RH2,#0x2
09d81e  jmpr cc_UGT,0x09d85e
09d820  mov r0,0xfe9e
09d824  caseD_ab: sub r0,r8
09d826  shr r0,#0x1
09d828  cmp r0,r7
09d82a  jmpr cc_C,0x09d85e
09d82c  mov r2,#0x0
09d82e  mov r0,0xfece
09d832  cmpb RL0,#0x2
09d834  jmpr cc_ULE,0x09d842
09d836  sub 0xfece,#0x2
09d83a  mov r0,0xfcfe
09d83e  add r0,#0x4
09d840  jmpr cc_UC,0x09d84a
09d842  LAB_09d842: mov 0xfece,#0x212
09d846  mov r0,#0xf758
09d84a  LAB_09d84a: mov 0xfcfe,r0
09d84e  mov r1,0xfe9e
09d852  mov [-r0],r1
09d854  mov [-r0],r1
09d856  mov 0xff96,#0x7f
09d85a  bset 0xfd8e.0xc
09d85c  jmpr cc_UC,0x09d89c
09d85e  LAB_09d85e: extr #0x1
09d860  bfldl 0xff70,#0x0,#0xff
09d864  bfldl 0xff68,#0x0,#0xff
09d868  atomic #0x1
09d86a  bfldl 0xff92,#0x0,#0xff
09d86e  atomic #0x1
09d870  bfldl 0xff96,#0x0,#0xff
09d874  bfldl 0xff66,#0x0,#0xff
09d878  bfldl 0xff6a,#0x0,#0xff
09d87c  bclr 0xff48.0x6
09d87e  bclr 0xff46.0x6
09d880  bclr 0xff50.0x6
09d882  bclr 0xff20.0x6
09d884  bclr 0xfd8c.0x6
09d886  bset 0xfd8c.0x3
09d888  bclr 0xfd90.0x0
09d88a  mov 0xf730,0xff1e
09d88e  mov 0xf732,0xff1e
09d892  bclr 0xfd8e.0x4
09d894  mov 0xf788,0xff1e
09d898  mov 0xf744,0xff1e
09d89c  LAB_09d89c: jmpa cc_UC,0x09daf2
*/
