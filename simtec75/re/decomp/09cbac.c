// crk_ang_second_tooth @ 09cbac  (208 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Second crank tooth: gives the first tooth time. Longer than 6250 timer ticks (33 ms) = engine
   stopped; shorter than 22 ticks (0.12 ms) = noise, start over with 0xF750 = 0x8080. Otherwise the
   engine counts as turning (0xFD8C.6), the tooth guess 0xCD46 starts from the cam level (0xCD40
   low, 0xCD41 high), 0xCD47 more good teeth are asked for, and events 8 and 9 are raised (every
   time the count starts, not only once) */

void crk_ang_second_tooth(void)

{
  ushort uVar1;
  short unaff_r9;
  
  uVar1 = CC15 - unaff_r9;
  if (uVar1 < 0x186b) {
    if (uVar1 < 0x16) {
      v_crk_flags = v_crk_flags & 0xfdff;
      v_crk_tooth_no = '\0';
      CC24 = 0x1002;
      T0 = (ushort)&PTR_DAT_071001;
      S0EIC = S0EIC & 0xff7f;
      v_crk_flags2 = v_crk_flags2 | 0x1000;
      _v_crk_sync_err = 0x8080;
      T78CON = T78CON & 0xffbf | 0x40;
      v_crk_flags3 = v_crk_flags3 & 0xfff9;
    }
    else {
      v_crk_flags = v_crk_flags | 0x40;
      if ((P2 & 0x2000) == 0) {
        v_crk_tooth_no = DAT_00cd40;
      }
      else {
        v_crk_tooth_no = DAT_00cd41;
      }
      v_crk_tooth_no = v_crk_tooth_no + '\x01';
      CC24 = CC24 + 1;
      v_sched_evt_enable = v_sched_evt_enable | 0x300;
      v_sched_evt_overrun =
           v_sched_evt_overrun & 0xfcff | v_sched_evt_overrun & 0x200 | v_sched_evt_pend & 0x200 |
           v_sched_evt_overrun & 0x100 | v_sched_evt_pend & 0x100;
      v_sched_evt_pend = v_sched_evt_pend & 0xfcff | 0x200 | v_sched_evt_enable & 0x100;
      v_tooth_period = uVar1;
      v_crk_flags3 = v_crk_flags3 & 0xfff9;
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
    v_seg_time_t1 = 0xffff;
    DAT_00f732 = 0xffff;
    v_crk_flags2 = v_crk_flags2 & 0xffef;
    v_seg_period_t5 = 0xffff;
    v_tooth_period_x120 = 0xffff;
    v_crk_flags3 = v_crk_flags3 & 0xfff8;
  }
  if (CC24 <= T0) {
    S0EIC = S0EIC | 0x80;
  }
  return;
}


/* ---- disassembly ----
09cbac  bclr 0xfd90.0x1
09cbae  bclr 0xfd90.0x2
09cbb0  mov r5,0xfe9e
09cbb4  sub r5,r9
09cbb6  mov r9,0xfe9e
09cbba  cmp r5,#0x186a
09cbbe  jmpr cc_UGT,0x09cc3a
09cbc0  cmp r5,#0x16
09cbc4  jmpr cc_C,0x09cc12
09cbc6  bset 0xfd8c.0x6
09cbc8  jb 0xffc0.0xd,0x09cbd8
09cbcc  mov r6,#0x0
09cbce  movb RL0,0xcd40
09cbd2  movb 0xcd46,RL0
09cbd6  jmpr cc_UC,0x09cbe4
09cbd8  LAB_09cbd8: mov r6,#0xffff
09cbdc  movb RL0,0xcd41
09cbe0  movb 0xcd46,RL0
09cbe4  LAB_09cbe4: subb 0xcd46,0xff1e
09cbe8  mov 0xf77c,r5
09cbec  mov r3,r5
09cbee  mov r1,r5
09cbf0  movbz r2,0xcd47
09cbf4  mov r4,#0xcc7c
09cbf8  sub 0xfe70,0xff1e
09cbfc  bset 0xfdf6.0x9
09cbfe  bor 0xfdf8.0x9,0xfdf4.0x9
09cc02  bmov 0xfdf4.0x9,0xfdf6.0x9
09cc06  bset 0xfdf6.0x8
09cc08  bor 0xfdf8.0x8,0xfdf4.0x8
09cc0c  bmov 0xfdf4.0x8,0xfdf6.0x8
09cc10  jmpr cc_UC,0x09cc78
09cc12  LAB_09cc12: bclr 0xff20.0x6
09cc14  bclr 0xfd8c.0x9
09cc16  movb 0xcd46,0xff1c
09cc1a  mov r4,#0xcbac
09cc1e  mov 0xfe70,#0x1002
09cc22  extr #0x1
09cc24  mov 0xfe50,#0x1001
09cc28  extr #0x1
09cc2a  bclr 0xff70.0x7
09cc2c  bset 0xfd8e.0xc
09cc2e  mov r0,#0x8080
09cc32  mov 0xf750,r0
09cc36  bset 0xff20.0x6
09cc38  jmpr cc_UC,0x09cc78
09cc3a  LAB_09cc3a: extr #0x1
09cc3c  bfldl 0xff70,#0x0,#0xff
09cc40  bfldl 0xff68,#0x0,#0xff
09cc44  atomic #0x1
09cc46  bfldl 0xff92,#0x0,#0xff
09cc4a  atomic #0x1
09cc4c  bfldl 0xff96,#0x0,#0xff
09cc50  bfldl 0xff66,#0x0,#0xff
09cc54  bfldl 0xff6a,#0x0,#0xff
09cc58  bclr 0xff48.0x6
09cc5a  bclr 0xff46.0x6
09cc5c  bclr 0xff50.0x6
09cc5e  bclr 0xff20.0x6
09cc60  bclr 0xfd8c.0x6
09cc62  bset 0xfd8c.0x3
09cc64  bclr 0xfd90.0x0
09cc66  mov 0xf730,0xff1e
09cc6a  mov 0xf732,0xff1e
09cc6e  bclr 0xfd8e.0x4
09cc70  mov 0xf788,0xff1e
09cc74  mov 0xf744,0xff1e
09cc78  LAB_09cc78: jmpa cc_UC,0x09dafa
*/
