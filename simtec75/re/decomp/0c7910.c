// sys_wdm_qa_react @ 0c7910  (140 bytes)

/* evaluates synthetic Level-2 reaction state bits in 0xFD5A.13..15 and v_mon_enable.0..1 from
   synthetic fault flags 0xFD5A.1..10 and v_mon_enable.2..3 */

void sys_wdm_qa_react(void)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar2 = v_mon_enable;
  uVar3 = PSW;
  if ((((((v_wdm_qa_flags & 2) == 0) && ((v_wdm_qa_flags & 4) == 0)) && ((v_wdm_qa_flags & 8) == 0))
      && (((((v_wdm_qa_flags & 0x10) == 0 && ((v_wdm_qa_flags & 0x20) == 0)) &&
           (((v_wdm_qa_flags & 0x40) == 0 &&
            (((v_wdm_qa_flags & 0x80) == 0 && ((v_wdm_qa_flags & 0x100) == 0)))))) &&
          ((v_wdm_qa_flags & 0x200) == 0)))) &&
     ((((v_wdm_qa_flags & 0x400) == 0 && ((v_mon_enable & 4) == 0)) && ((v_mon_enable & 8) == 0))))
  {
    uVar1 = (PSW & 8) >> 3 ^ 1;
    uVar3 = PSW & 0xffbf | uVar1 << 6;
    if (uVar1 == 0) {
      uVar2 = (PSW & 8) >> 3 ^ 1;
      PSW = PSW & 0xffbf | uVar2 << 6;
      if (uVar2 != 0) {
        v_wdm_qa_flags = v_wdm_qa_flags | 0x2000;
        v_mon_enable = v_mon_enable | 3;
        return;
      }
      if ((v_wdm_qa_flags & 0x2000) == 0) {
        return;
      }
      v_wdm_qa_flags = v_wdm_qa_flags & 0xdfff;
      v_mon_enable = v_mon_enable & 0xfffc;
      return;
    }
  }
  PSW = uVar3;
  v_mon_enable = v_mon_enable | 2;
  uVar3 = PSW;
  if ((uVar2 & 8) == 0) {
    uVar1 = (PSW & 8) >> 3 ^ 1;
    uVar3 = PSW & 0xffbf | uVar1 << 6;
    if (uVar1 == 0) {
      uVar1 = (PSW & 8) >> 3 ^ 1;
      PSW = PSW & 0xffbf | uVar1 << 6;
      uVar3 = PSW;
      if (uVar1 == 0) {
        v_wdm_qa_flags = v_wdm_qa_flags | 0x4000;
        return;
      }
    }
  }
  PSW = uVar3;
  v_mon_enable = uVar2 | 3;
  if ((uVar2 & 8) == 0) {
    return;
  }
  v_wdm_qa_flags = v_wdm_qa_flags | 0x8000;
  return;
}


/* ---- disassembly ----
0c7910  mov r12,#0x0
0c7912  bmov r12.0x0,0xfd5a.0xb
0c7916  mov r13,#0x0
0c7918  bmov r13.0x0,0xfd5a.0xc
0c791c  jb 0xfd5a.0x1,0x0c7956
0c7920  jb 0xfd5a.0x2,0x0c7956
0c7924  jb 0xfd5a.0x3,0x0c7956
0c7928  jb 0xfd5a.0x4,0x0c7956
0c792c  jb 0xfd5a.0x5,0x0c7956
0c7930  jb 0xfd5a.0x6,0x0c7956
0c7934  jb 0xfd5a.0x7,0x0c7956
0c7938  jb 0xfd5a.0x8,0x0c7956
0c793c  jb 0xfd5a.0x9,0x0c7956
0c7940  jb 0xfd5a.0xa,0x0c7956
0c7944  jb 0xfd5c.0x2,0x0c7956
0c7948  jb 0xfd5c.0x3,0x0c7956
0c794c  cmp r12,#0x0
0c794e  bmovn 0xff10.0x6,0xff10.0x3
0c7952  jnb 0xff10.0x6,0x0c797e
0c7956  LAB_0c7956: bset 0xfd5c.0x1
0c7958  jb 0xfd5c.0x3,0x0c7970
0c795c  cmp r12,#0x0
0c795e  bmovn 0xff10.0x6,0xff10.0x3
0c7962  jb 0xff10.0x6,0x0c7970
0c7966  cmp r13,#0x0
0c7968  bmovn 0xff10.0x6,0xff10.0x3
0c796c  jnb 0xff10.0x6,0x0c797a
0c7970  LAB_0c7970: bset 0xfd5c.0x0
0c7972  jnb 0xfd5c.0x3,0x0c799a
0c7976  bset 0xfd5a.0xf
0c7978  rets
0c797a  LAB_0c797a: bset 0xfd5a.0xe
0c797c  rets
0c797e  LAB_0c797e: cmp r13,#0x0
0c7980  bmovn 0xff10.0x6,0xff10.0x3
0c7984  jnb 0xff10.0x6,0x0c7990
0c7988  bset 0xfd5a.0xd
0c798a  bset 0xfd5c.0x1
0c798c  bset 0xfd5c.0x0
0c798e  rets
0c7990  LAB_0c7990: jnb 0xfd5a.0xd,0x0c799a
0c7994  bclr 0xfd5c.0x1
0c7996  bclr 0xfd5c.0x0
0c7998  bclr 0xfd5a.0xd
0c799a  LAB_0c799a: rets
*/
