// diag_runtime_min_check @ 09f50a  (56 bytes)

/* Helper (09f35e): validates dual-redundant 32-bit runtime minute counter 0xE76E:0xE770 against
   mirrors 0xE772:0xE774 via 09aa9e; sets PSW.USR0 on mismatch */

void diag_runtime_min_check(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  
  sys_pair16_check(0xe770,0xe774);
  uVar1 = PSW;
  if ((uVar1 & 0x40) == 0) {
    sys_pair16_check(0xe76e,0xe772);
    uVar1 = PSW;
    if ((uVar1 & 0x40) == 0) {
      uVar1 = PSW;
      PSW = uVar1 & 0xffbf;
      goto LAB_09f536;
    }
  }
  uVar1 = PSW;
  PSW = uVar1 | 0x40;
LAB_09f536:
  uVar1 = PSW;
  uVar2 = PSW;
  uVar3 = PSW;
  PSW = uVar3 & 0xffbf | uVar1 & 0x40;
  return;
}


/* ---- disassembly ----
09f50a  mov [-r0],r9
09f50c  mov r12,#0xe770
09f510  mov r13,#0xe774
09f514  calls 0x09aa9e
09f518  jb 0xff10.0x6,0x09f530
09f51c  jmpr cc_UC,0x09f51e
09f51e  LAB_09f51e: mov r12,#0xe76e
09f522  mov r13,#0xe772
09f526  calls 0x09aa9e
09f52a  jb 0xff10.0x6,0x09f530
09f52e  jmpr cc_UC,0x09f534
09f530  LAB_09f530: bset 0xff10.0x6
09f532  jmpr cc_UC,0x09f536
09f534  LAB_09f534: bclr 0xff10.0x6
09f536  LAB_09f536: bmov r9.0x0,0xff10.0x6
09f53a  bmov 0xff10.0x6,r9.0x0
09f53e  mov r9,[r0+]
09f540  rets
*/
