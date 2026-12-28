// FUN_0cdac4 @ 0cdac4  (92 bytes)

void FUN_0cdac4(short param_1)

{
  ushort uVar1;
  
  FUN_0cdb80();
  uVar1 = PSW;
  if ((uVar1 & 0x40) == 0) {
    FUN_0e99ca();
    uVar1 = PSW;
    if ((uVar1 & 0x40) == 0) {
      FUN_09acec();
      uVar1 = PSW;
      if ((uVar1 & 0x40) == 0) {
        FUN_0e99b6();
        uVar1 = PSW;
        if ((uVar1 & 0x40) == 0) {
          if (param_1 == 0x5aa5) {
            FUN_0de55a(0x122,0x24,0x7632,0xac53);
          }
          else {
            FUN_09a3cc();
            FUN_0de55a(0x122,0x24,0x7632,0x53ac);
          }
        }
      }
    }
  }
  return;
}


/* ---- disassembly ----
0cdac4  mov [-r0],r12
0cdac6  calls 0x0cdb80
0cdaca  jb 0xff10.0x6,0x0cdb1c
0cdace  calls 0x0e99ca
0cdad2  jb 0xff10.0x6,0x0cdb1c
0cdad6  calls 0x09acec
0cdada  jb 0xff10.0x6,0x0cdb1c
0cdade  calls 0x0e99b6
0cdae2  jb 0xff10.0x6,0x0cdb1c
0cdae6  mov r4,[r0]
0cdae8  cmp r4,#0x5aa5
0cdaec  jmpr cc_NE,0x0cdb04
0cdaee  mov r12,#0x122
0cdaf2  mov r13,#0x24
0cdaf6  mov r14,#0x7632
0cdafa  mov r15,#0xac53
0cdafe  calls 0x0de55a
0cdb02  jmpr cc_UC,0x0cdb1c
0cdb04  LAB_0cdb04: calls 0x09a3cc
0cdb08  mov r12,#0x122
0cdb0c  mov r13,#0x24
0cdb10  mov r14,#0x7632
0cdb14  mov r15,#0x53ac
0cdb18  calls 0x0de55a
0cdb1c  LAB_0cdb1c: add r0,#0x2
0cdb1e  rets
*/
