// sys_wdm_qa_cut_chk @ 0ccab0  (64 bytes)

/* Level-3 WDM Q/A self-test limp-RPM cut check (copy of mon_limp_rpm_check 09597e): checks 0xE290 >
   0xF1CF1 (47) and 0xE488&0xF != 0 using 0xF174B/0xF17A1 -> 0xFDBA.15 (S75 0c78d2) */

void sys_wdm_qa_cut_chk(void)

{
  byte bVar1;
  ushort uVar2;
  
  uVar2 = v_wdm_qa_flags_a;
  if ((((uVar2 & 2) == 0) || (bVar1 = DAT_00e290, bVar1 <= c_wdm_qa_limp_rpm)) ||
     (bVar1 = DAT_00e488, (bVar1 & 0xf) == 0)) {
    sys_wdm_qa_cnt_dec(0xe296,0);
  }
  else {
    sys_wdm_qa_cnt_inc(0xe296,0,c_wdm_qa_cut_step,c_wdm_qa_cut_lim);
    uVar2 = PSW;
    if ((uVar2 & 0x40) != 0) {
      uVar2 = v_wdm_qa_flags_b;
      v_wdm_qa_flags_b = uVar2 | 0x8000;
      return;
    }
  }
  return;
}


/* ---- disassembly ----
0ccab0  jnb 0xfdb8.0x1,0x0ccae4
0ccab4  movb RL4,0xe290
0ccab8  cmpb RL4,0x1cf1
0ccabc  jmpr cc_ULE,0x0ccae4
0ccabe  movb RL5,0xe488
0ccac2  andb RL5,#0xf
0ccac6  cmpb RL5,#0x0
0ccac8  jmpr cc_EQ,0x0ccae4
0ccaca  mov r12,#0xe296
0ccace  mov r13,#0x0
0ccad0  movbz r14,0x174b
0ccad4  movbz r15,0x17a1
0ccad8  calls 0x0cc5d8
0ccadc  jnb 0xff10.0x6,0x0ccaee
0ccae0  bset 0xfdba.0xf
0ccae2  rets
0ccae4  LAB_0ccae4: mov r12,#0xe296
0ccae8  mov r13,#0x0
0ccaea  calls 0x0cc5fe
0ccaee  LAB_0ccaee: rets
*/
