// FUN_0cd912 @ 0cd912  (434 bytes)

void FUN_0cd912(void)

{
  char cVar1;
  ushort uVar2;
  
  FUN_0cdb80();
  uVar2 = PSW;
  if ((uVar2 & 0x40) == 0) {
    FUN_0e99ca();
    uVar2 = PSW;
    if ((uVar2 & 0x40) == 0) {
      FUN_09acec();
      uVar2 = PSW;
      if ((uVar2 & 0x40) == 0) {
        FUN_0e99b6();
        uVar2 = PSW;
        if ((uVar2 & 0x40) == 0) {
          FUN_0cdb20();
          uVar2 = PSW;
          if ((uVar2 & 0x40) == 0) {
            FUN_0e99ce();
            uVar2 = PSW;
            if ((uVar2 & 0x40) == 0) {
              FUN_0e99ba();
              uVar2 = PSW;
              if ((uVar2 & 0x40) == 0) {
                FUN_0debb4(0x122,0x24,0x7620);
                uVar2 = DAT_00fd5c;
                DAT_00fd5c = uVar2 | 0x20;
                if (DAT_00227a == '\0') {
                  uVar2 = DAT_00fdf8;
                  DAT_00fdf8 = uVar2 & 0xfffd;
                }
                uVar2 = DAT_00fd90;
                if ((((uVar2 & 0x200) == 0) || (uVar2 = DAT_00fd90, (uVar2 & 8) == 0)) &&
                   ((DAT_00227a == '\0' || (uVar2 = DAT_00fdf8, (uVar2 & 2) != 0)))) {
                  cVar1 = DAT_00e799;
                  if (cVar1 != -1) {
                    FUN_09aa26((short)&DAT_00e799,cVar1 + '\x01');
                  }
                  uVar2 = DAT_00fd90;
                  if ((uVar2 & 8) == 0) {
                    FUN_09ad2c();
                    FUN_0e9a02();
                    FUN_0dde54();
                  }
                  FUN_0ddf12();
                  return;
                }
                FUN_0e99e8();
                FUN_0ddee4();
                FUN_09ad2c();
                FUN_09ad12();
                FUN_0e9a02();
                FUN_0e99de();
                FUN_0dde54();
                FUN_0ddec8();
                FUN_0ddec6();
                FUN_09ad02();
                if (DAT_00227a == '\0') {
                  return;
                }
                uVar2 = DAT_00fdf8;
                DAT_00fdf8 = uVar2 | 2;
                return;
              }
            }
          }
        }
      }
    }
  }
  FUN_0debb4(0x122,0x24,0x7632);
  FUN_0e99e8();
  FUN_0ddee4();
  if (DAT_00227a == '\0') {
    uVar2 = DAT_00fdf8;
    DAT_00fdf8 = uVar2 & 0xfffd;
  }
  uVar2 = DAT_00fd90;
  if ((uVar2 & 8) != 0) {
    uVar2 = DAT_00fd90;
    if (((uVar2 & 0x200) == 0) && ((DAT_00227a == '\0' || (uVar2 = DAT_00fdf8, (uVar2 & 2) != 0))))
    {
      FUN_0cdb80();
      uVar2 = PSW;
      if ((uVar2 & 0x40) == 0) {
        FUN_0e99ca();
        uVar2 = PSW;
        if ((uVar2 & 0x40) == 0) {
          FUN_09acec();
          uVar2 = PSW;
          if ((uVar2 & 0x40) == 0) {
            FUN_0e99b6();
            uVar2 = PSW;
            if ((uVar2 & 0x40) == 0) {
              uVar2 = DAT_00fd90;
              if ((uVar2 & 0x40) != 0) {
                cVar1 = DAT_00e79a;
                if (cVar1 != -1) {
                  FUN_09aa26((short)&DAT_00e79a,cVar1 + '\x01');
                }
                FUN_0ddec6();
                return;
              }
              uVar2 = DAT_00fd90;
              if ((uVar2 & 0x80) == 0) {
                return;
              }
              cVar1 = DAT_00e79a;
              if (cVar1 != -1) {
                FUN_09aa26((short)&DAT_00e79a,cVar1 + '\x01');
              }
              FUN_0ddec6();
              FUN_0ddf12();
              return;
            }
          }
        }
      }
    }
    FUN_09ad2c();
    FUN_09ad12();
    FUN_0e9a02();
    FUN_0e99de();
    FUN_0dde54();
    FUN_0ddec8();
    FUN_0ddec6();
    FUN_09ad02();
    if (DAT_00227a == '\0') {
      return;
    }
    uVar2 = DAT_00fdf8;
    DAT_00fdf8 = uVar2 | 2;
    return;
  }
  FUN_09ad2c();
  FUN_09ad12();
  FUN_0e9a02();
  FUN_0e99de();
  FUN_0dde54();
  FUN_0ddede();
  FUN_0ddec6();
  FUN_09ad02();
  return;
}


/* ---- disassembly ----
0cd912  calls 0x0cdb80
0cd916  jb 0xff10.0x6,0x0cd9dc
0cd91a  calls 0x0e99ca
0cd91e  jb 0xff10.0x6,0x0cd9dc
0cd922  calls 0x09acec
0cd926  jb 0xff10.0x6,0x0cd9dc
0cd92a  calls 0x0e99b6
0cd92e  jb 0xff10.0x6,0x0cd9dc
0cd932  calls 0x0cdb20
0cd936  jb 0xff10.0x6,0x0cd9dc
0cd93a  calls 0x0e99ce
0cd93e  jb 0xff10.0x6,0x0cd9dc
0cd942  calls 0x0e99ba
0cd946  jb 0xff10.0x6,0x0cd9dc
0cd94a  mov r12,#0x122
0cd94e  mov r13,#0x24
0cd952  mov r14,#0x7620
0cd956  calls 0x0debb4
0cd95a  bset 0xfd5c.0x5
0cd95c  movb RL4,0x227a
0cd960  cmpb RL4,#0x0
0cd962  jmpr cc_NE,0x0cd966
0cd964  bclr 0xfdf8.0x1
0cd966  LAB_0cd966: jnb 0xfd90.0x9,0x0cd96e
0cd96a  jb 0xfd90.0x3,0x0cd97a
0cd96e  LAB_0cd96e: movb RL4,0x227a
0cd972  cmpb RL4,#0x0
0cd974  jmpr cc_EQ,0x0cd9b0
0cd976  jb 0xfdf8.0x1,0x0cd9b0
0cd97a  LAB_0cd97a: calls 0x0e99e8
0cd97e  calls 0x0ddee4
0cd982  calls 0x09ad2c
0cd986  calls 0x09ad12
0cd98a  calls 0x0e9a02
0cd98e  calls 0x0e99de
0cd992  calls 0x0dde54
0cd996  calls 0x0ddec8
0cd99a  calls 0x0ddec6
0cd99e  calls 0x09ad02
0cd9a2  movb RL4,0x227a
0cd9a6  cmpb RL4,#0x0
0cd9a8  jmpa cc_EQ,0x0cdac2
0cd9ac  bset 0xfdf8.0x1
0cd9ae  rets
0cd9b0  LAB_0cd9b0: movb RL4,0xe799
0cd9b4  cmpb RL4,#0xff
0cd9b8  jmpr cc_EQ,0x0cd9c6
0cd9ba  mov r12,#0xe799
0cd9be  addb RL4,#0x1
0cd9c0  movbz r13,RL4
0cd9c2  calls 0x09aa26
0cd9c6  LAB_0cd9c6: jb 0xfd90.0x3,0x0cd9d6
0cd9ca  calls 0x09ad2c
0cd9ce  calls 0x0e9a02
0cd9d2  calls 0x0dde54
0cd9d6  LAB_0cd9d6: calls 0x0ddf12
0cd9da  rets
0cd9dc  LAB_0cd9dc: mov r12,#0x122
0cd9e0  mov r13,#0x24
0cd9e4  mov r14,#0x7632
0cd9e8  calls 0x0debb4
0cd9ec  calls 0x0e99e8
0cd9f0  calls 0x0ddee4
0cd9f4  movb RL4,0x227a
0cd9f8  cmpb RL4,#0x0
0cd9fa  jmpr cc_NE,0x0cd9fe
0cd9fc  bclr 0xfdf8.0x1
0cd9fe  LAB_0cd9fe: jb 0xfd90.0x3,0x0cda24
0cda02  calls 0x09ad2c
0cda06  calls 0x09ad12
0cda0a  calls 0x0e9a02
0cda0e  calls 0x0e99de
0cda12  calls 0x0dde54
0cda16  calls 0x0ddede
0cda1a  calls 0x0ddec6
0cda1e  calls 0x09ad02
0cda22  rets
0cda24  LAB_0cda24: jb 0xfd90.0x9,0x0cda54
0cda28  movb RL4,0x227a
0cda2c  cmpb RL4,#0x0
0cda2e  jmpr cc_EQ,0x0cda34
0cda30  jnb 0xfdf8.0x1,0x0cda54
0cda34  LAB_0cda34: calls 0x0cdb80
0cda38  jb 0xff10.0x6,0x0cda54
0cda3c  calls 0x0e99ca
0cda40  jb 0xff10.0x6,0x0cda54
0cda44  calls 0x09acec
0cda48  jb 0xff10.0x6,0x0cda54
0cda4c  calls 0x0e99b6
0cda50  jnb 0xff10.0x6,0x0cda80
0cda54  LAB_0cda54: calls 0x09ad2c
0cda58  calls 0x09ad12
0cda5c  calls 0x0e9a02
0cda60  calls 0x0e99de
0cda64  calls 0x0dde54
0cda68  calls 0x0ddec8
0cda6c  calls 0x0ddec6
0cda70  calls 0x09ad02
0cda74  movb RL4,0x227a
0cda78  cmpb RL4,#0x0
0cda7a  jmpr cc_EQ,0x0cdac2
0cda7c  bset 0xfdf8.0x1
0cda7e  rets
0cda80  LAB_0cda80: jnb 0xfd90.0x6,0x0cdaa0
0cda84  movb RL4,0xe79a
0cda88  cmpb RL4,#0xff
0cda8c  jmpr cc_EQ,0x0cda9a
0cda8e  mov r12,#0xe79a
0cda92  addb RL4,#0x1
0cda94  movbz r13,RL4
0cda96  calls 0x09aa26
0cda9a  LAB_0cda9a: calls 0x0ddec6
0cda9e  rets
0cdaa0  LAB_0cdaa0: jnb 0xfd90.0x7,0x0cdac2
0cdaa4  movb RL4,0xe79a
0cdaa8  cmpb RL4,#0xff
0cdaac  jmpr cc_EQ,0x0cdaba
0cdaae  mov r12,#0xe79a
0cdab2  addb RL4,#0x1
0cdab4  movbz r13,RL4
0cdab6  calls 0x09aa26
0cdaba  LAB_0cdaba: calls 0x0ddec6
0cdabe  calls 0x0ddf12
0cdac2  LAB_0cdac2: rets
*/
