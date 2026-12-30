// sys_wdm_qa_react @ 0ccaf0  (140 bytes)

/* Level-3 WDM Q/A self-test reaction evaluator (copy of mon_reaction_eval 094456): combines
   0xFDB8/0xFDBA fault bits into reaction flags 0xFDBA.7/.10..13 (S75 0c7910) */

void sys_wdm_qa_react(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  
  uVar2 = v_wdm_qa_flags_b;
  uVar2 = v_wdm_qa_flags_b;
  uVar1 = v_wdm_qa_flags_a;
  if ((((((uVar1 & 4) == 0) && (uVar1 = v_wdm_qa_flags_a, (uVar1 & 8) == 0)) &&
       (uVar1 = v_wdm_qa_flags_a, (uVar1 & 0x10) == 0)) &&
      ((((uVar1 = v_wdm_qa_flags_a, (uVar1 & 0x20) == 0 &&
         (uVar1 = v_wdm_qa_flags_a, (uVar1 & 0x40) == 0)) &&
        ((uVar1 = v_wdm_qa_flags_a, (uVar1 & 0x80) == 0 &&
         ((uVar1 = v_wdm_qa_flags_a, (uVar1 & 0x100) == 0 &&
          (uVar1 = v_wdm_qa_flags_a, (uVar1 & 0x200) == 0)))))) &&
       (uVar1 = v_wdm_qa_flags_a, (uVar1 & 0x400) == 0)))) &&
     (((uVar1 = v_wdm_qa_flags_a, (uVar1 & 0x800) == 0 &&
       (uVar1 = v_wdm_qa_flags_b, (uVar1 & 0x4000) == 0)) &&
      (uVar1 = v_wdm_qa_flags_b, (uVar1 & 0x8000) == 0)))) {
    uVar2 = PSW;
    uVar1 = PSW;
    uVar3 = PSW;
    PSW = uVar3 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
    uVar1 = PSW;
    if ((uVar1 & 0x40) == 0) {
      uVar2 = PSW;
      uVar1 = PSW;
      uVar3 = PSW;
      PSW = uVar3 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
      uVar1 = PSW;
      if ((uVar1 & 0x40) != 0) {
        uVar1 = v_wdm_qa_flags_b;
        v_wdm_qa_flags_b = uVar1 | 0x80;
        uVar1 = v_wdm_qa_flags_b;
        v_wdm_qa_flags_b = uVar1 | 0x2000;
        uVar1 = v_wdm_qa_flags_b;
        v_wdm_qa_flags_b = uVar1 | 0x1000;
        return;
      }
      uVar1 = v_wdm_qa_flags_b;
      if ((uVar1 & 0x80) == 0) {
        return;
      }
      uVar1 = v_wdm_qa_flags_b;
      v_wdm_qa_flags_b = uVar1 & 0xdfff;
      uVar1 = v_wdm_qa_flags_b;
      v_wdm_qa_flags_b = uVar1 & 0xefff;
      uVar1 = v_wdm_qa_flags_b;
      v_wdm_qa_flags_b = uVar1 & 0xff7f;
      return;
    }
  }
  uVar1 = v_wdm_qa_flags_b;
  v_wdm_qa_flags_b = uVar1 | 0x2000;
  uVar1 = v_wdm_qa_flags_b;
  if ((uVar1 & 0x8000) == 0) {
    uVar2 = PSW;
    uVar1 = PSW;
    uVar3 = PSW;
    PSW = uVar3 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
    uVar1 = PSW;
    if ((uVar1 & 0x40) == 0) {
      uVar2 = PSW;
      uVar1 = PSW;
      uVar3 = PSW;
      PSW = uVar3 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
      uVar1 = PSW;
      if ((uVar1 & 0x40) == 0) {
        uVar1 = v_wdm_qa_flags_b;
        v_wdm_qa_flags_b = uVar1 | 0x400;
        return;
      }
    }
  }
  uVar1 = v_wdm_qa_flags_b;
  v_wdm_qa_flags_b = uVar1 | 0x1000;
  uVar1 = v_wdm_qa_flags_b;
  if ((uVar1 & 0x8000) == 0) {
    return;
  }
  uVar1 = v_wdm_qa_flags_b;
  v_wdm_qa_flags_b = uVar1 | 0x800;
  return;
}


/* ---- disassembly ----
0ccaf0  mov r13,#0x0
0ccaf2  bmov r13.0x0,0xfdba.0x5
0ccaf6  mov r12,#0x0
0ccaf8  bmov r12.0x0,0xfdba.0x6
0ccafc  jb 0xfdb8.0x2,0x0ccb36
0ccb00  jb 0xfdb8.0x3,0x0ccb36
0ccb04  jb 0xfdb8.0x4,0x0ccb36
0ccb08  jb 0xfdb8.0x5,0x0ccb36
0ccb0c  jb 0xfdb8.0x6,0x0ccb36
0ccb10  jb 0xfdb8.0x7,0x0ccb36
0ccb14  jb 0xfdb8.0x8,0x0ccb36
0ccb18  jb 0xfdb8.0x9,0x0ccb36
0ccb1c  jb 0xfdb8.0xa,0x0ccb36
0ccb20  jb 0xfdb8.0xb,0x0ccb36
0ccb24  jb 0xfdba.0xe,0x0ccb36
0ccb28  jb 0xfdba.0xf,0x0ccb36
0ccb2c  cmp r13,#0x0
0ccb2e  bmovn 0xff10.0x6,0xff10.0x3
0ccb32  jnb 0xff10.0x6,0x0ccb5e
0ccb36  LAB_0ccb36: bset 0xfdba.0xd
0ccb38  jb 0xfdba.0xf,0x0ccb50
0ccb3c  cmp r13,#0x0
0ccb3e  bmovn 0xff10.0x6,0xff10.0x3
0ccb42  jb 0xff10.0x6,0x0ccb50
0ccb46  cmp r12,#0x0
0ccb48  bmovn 0xff10.0x6,0xff10.0x3
0ccb4c  jnb 0xff10.0x6,0x0ccb5a
0ccb50  LAB_0ccb50: bset 0xfdba.0xc
0ccb52  jnb 0xfdba.0xf,0x0ccb7a
0ccb56  bset 0xfdba.0xb
0ccb58  rets
0ccb5a  LAB_0ccb5a: bset 0xfdba.0xa
0ccb5c  rets
0ccb5e  LAB_0ccb5e: cmp r12,#0x0
0ccb60  bmovn 0xff10.0x6,0xff10.0x3
0ccb64  jnb 0xff10.0x6,0x0ccb70
0ccb68  bset 0xfdba.0x7
0ccb6a  bset 0xfdba.0xd
0ccb6c  bset 0xfdba.0xc
0ccb6e  rets
0ccb70  LAB_0ccb70: jnb 0xfdba.0x7,0x0ccb7a
0ccb74  bclr 0xfdba.0xd
0ccb76  bclr 0xfdba.0xc
0ccb78  bclr 0xfdba.0x7
0ccb7a  LAB_0ccb7a: rets
*/
