// crk_isr_t5_stall @ 09dd34  (140 bytes)

/* CORRECTS io_isr_t5 in 02_sys.tsv: already named crk_isr_t5_stall in 03_099.tsv (T5 overflow stall
   watchdog) */

void crk_isr_t5_stall(void)

{
  undefined1 *puVar1;
  
  v_t5_ovf = v_t5_ovf + 1;
  if ((v_crk_flags2 & 0x1000) == 0) {
    if (T7 == v_crk_stall_t0) {
      v_crk_stall_cnt = (undefined1 *)((short)v_crk_stall_cnt + 1);
      if ((v_crk_flags & 0x20) == 0) {
        if ((v_crk_flags3 & 1) == 0) {
          puVar1 = (undefined1 *)&DAT_070016;
        }
        else {
          puVar1 = (undefined1 *)&DAT_070001;
        }
      }
      else if ((v_crk_flags2 & 4) == 0) {
        puVar1 = (undefined1 *)0x0;
      }
      else {
        puVar1 = (undefined1 *)&DAT_070016;
      }
      if (v_crk_stall_cnt <= puVar1) {
        return;
      }
      __atomic(1);
      __atomic(1);
      v_seg_time_t1 = 0xffff;
      DAT_00f732 = 0xffff;
      v_tooth_period_x120 = 0xffff;
      v_seg_period_t5 = 0xffff;
      v_crk_flags = v_crk_flags & 0xffbf | 8;
      v_crk_flags2 = v_crk_flags2 & 0xffef;
      v_crk_flags3 = v_crk_flags3 & 0xfffe;
      T78CON = T78CON & 0xffbf;
      T5CON = T5CON & 0xffbf;
      T6CON = T6CON & 0xffbf;
      T01CON = T01CON & 0xffbf;
      T5IC = T5IC | 0xff;
      T6IC = T6IC | 0xff;
      CRIC = CRIC | 0xff;
      S0EIC = S0EIC | 0xff;
      CC13IC = CC13IC | 0xff;
      CC15IC = CC15IC | 0xff;
      return;
    }
  }
  else {
    v_crk_flags2 = v_crk_flags2 & 0xefff;
  }
  v_crk_stall_cnt = (undefined1 *)0x0;
  v_crk_stall_t0 = T0;
  return;
}


/* ---- disassembly ----
09dd34  scxt 0xfe10,#0xf2da
09dd38  sub 0xf782,0xff1e
09dd3c  jbc 0xfd8e.0xc,0x09ddb2
09dd40  mov r0,0xf050
09dd44  cmp r0,0xf74e
09dd48  jmpr cc_NE,0x09ddb2
09dd4a  sub 0xf780,0xff1e
09dd4e  jnb 0xfd8c.0x5,0x09dd60
09dd52  jb 0xfd8e.0x2,0x09dd5a
09dd56  mov r0,#0x0
09dd58  jmpr cc_UC,0x09dd6c
09dd5a  LAB_09dd5a: mov r0,#0x16
09dd5e  jmpr cc_UC,0x09dd6c
09dd60  LAB_09dd60: jnb 0xfd90.0x0,0x09dd68
09dd64  mov r0,#0x1
09dd66  jmpr cc_UC,0x09dd6c
09dd68  LAB_09dd68: mov r0,#0x16
09dd6c  LAB_09dd6c: cmp r0,0xf780
09dd70  jmpr cc_NC,0x09ddbc
09dd72  extr #0x1
09dd74  bfldl 0xff70,#0x0,#0xff
09dd78  bfldl 0xff68,#0x0,#0xff
09dd7c  atomic #0x1
09dd7e  bfldl 0xff92,#0x0,#0xff
09dd82  atomic #0x1
09dd84  bfldl 0xff96,#0x0,#0xff
09dd88  bfldl 0xff66,#0x0,#0xff
09dd8c  bfldl 0xff6a,#0x0,#0xff
09dd90  bclr 0xff48.0x6
09dd92  bclr 0xff46.0x6
09dd94  bclr 0xff50.0x6
09dd96  bclr 0xff20.0x6
09dd98  bclr 0xfd8c.0x6
09dd9a  bset 0xfd8c.0x3
09dd9c  bclr 0xfd90.0x0
09dd9e  mov 0xf730,0xff1e
09dda2  mov 0xf732,0xff1e
09dda6  bclr 0xfd8e.0x4
09dda8  mov 0xf788,0xff1e
09ddac  mov 0xf744,0xff1e
09ddb0  jmpr cc_UC,0x09ddbc
09ddb2  LAB_09ddb2: extr #0x1
09ddb4  mov 0xf74e,0xfe50
09ddb8  mov 0xf780,0xff1c
09ddbc  LAB_09ddbc: pop 0xfe10
09ddbe  reti
*/
