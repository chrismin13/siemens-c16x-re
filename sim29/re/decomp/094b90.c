// FUN_094b90 @ 094b90  (1320 bytes)

void FUN_094b90(void)

{
  ushort uVar1;
  undefined1 uVar2;
  byte bVar3;
  undefined2 uVar4;
  ushort uVar5;
  ushort uVar6;
  ushort uVar7;
  ushort uVar8;
  ushort uVar9;
  ushort uVar10;
  char cVar11;
  
  DAT_00e48a = 0;
  DAT_00e48a = 0x10;
  uVar1 = DAT_00fd18;
  if (((((((uVar1 & 0x4000) == 0) && (uVar1 = DAT_00fd5c, (uVar1 & 0x10) == 0)) &&
        (uVar1 = DAT_00fd84, (uVar1 & 0x20) == 0)) &&
       (((uVar1 = DAT_00fd84, (uVar1 & 0x40) == 0 && (uVar1 = DAT_00fd84, (uVar1 & 0x400) == 0)) &&
        ((uVar1 = DAT_00fd84, (uVar1 & 0x1000) == 0 &&
         ((uVar1 = DAT_00fd84, (uVar1 & 0x800) == 0 && (uVar1 = DAT_00fd64, (uVar1 & 0x2000) == 0)))
         ))))) && (uVar1 = DAT_00fd52, (uVar1 & 8) == 0)) &&
     (((uVar1 = DAT_00fd52, (uVar1 & 4) == 0 && (uVar1 = DAT_00fd22, (uVar1 & 1) == 0)) &&
      (uVar1 = DAT_00fd2c, (uVar1 & 0x800) == 0)))) {
    DAT_00e48a = 0x90;
    cVar11 = DAT_00e2a9;
    if (cVar11 == '\0') {
      DAT_00e48a = 0xb0;
    }
    else {
      cVar11 = DAT_00e2a9;
      DAT_00e2a9 = cVar11 + -1;
    }
  }
  else {
    uVar1 = DAT_00fd58;
    if ((uVar1 & 0x400) == 0) {
      uVar1 = DAT_00fd18;
      if ((uVar1 & 0x4000) == 0) {
        uVar1 = DAT_00fd5c;
        if ((uVar1 & 0x10) == 0) {
          uVar1 = DAT_00fd84;
          if ((uVar1 & 0x20) == 0) {
            uVar1 = DAT_00fd84;
            if ((uVar1 & 0x40) == 0) {
              uVar1 = DAT_00fd84;
              if ((uVar1 & 0x400) == 0) {
                uVar1 = DAT_00fd84;
                if ((uVar1 & 0x1000) == 0) {
                  uVar1 = DAT_00fd84;
                  if ((uVar1 & 0x800) == 0) {
                    uVar1 = DAT_00fd64;
                    if ((uVar1 & 0x2000) == 0) {
                      uVar1 = DAT_00fd52;
                      if ((uVar1 & 8) == 0) {
                        uVar1 = DAT_00fd52;
                        if ((uVar1 & 4) == 0) {
                          uVar1 = DAT_00fd22;
                          if ((uVar1 & 1) == 0) {
                            uVar1 = DAT_00fd2c;
                            if ((uVar1 & 0x800) != 0) {
                              DAT_00e2a5 = 0xc;
                              uVar1 = DAT_00fd5a;
                              bVar3 = DAT_00e2a5;
                              DAT_00e2a5 = bVar3 | (byte)((uVar1 & 1) << 5);
                              uVar1 = DAT_00fd6e;
                              bVar3 = DAT_00e2a5;
                              DAT_00e2a5 = bVar3 | (byte)(((uVar1 & 8) >> 3) << 6);
                              uVar2 = DAT_00e39e;
                              DAT_00e2a6 = uVar2;
                              uVar2 = DAT_00e0f3;
                              DAT_00e2a7 = uVar2;
                              uVar2 = DAT_00e0f2;
                              DAT_00e2a8 = uVar2;
                            }
                          }
                          else {
                            DAT_00e2a5 = 0xb;
                            uVar1 = DAT_00fd84;
                            bVar3 = DAT_00e2a5;
                            DAT_00e2a5 = bVar3 | (byte)(((uVar1 & 0x2000) >> 0xd) << 5);
                            uVar1 = DAT_00fd84;
                            bVar3 = DAT_00e2a5;
                            DAT_00e2a5 = bVar3 | (byte)(((uVar1 & 0x4000) >> 0xe) << 6);
                            uVar1 = DAT_00fd84;
                            bVar3 = DAT_00e2a5;
                            DAT_00e2a5 = bVar3 | (byte)((uVar1 >> 0xf) << 7);
                            uVar2 = DAT_00e095;
                            DAT_00e2a6 = uVar2;
                            uVar2 = DAT_00e096;
                            DAT_00e2a7 = uVar2;
                            uVar2 = DAT_00e382;
                            DAT_00e2a8 = uVar2;
                          }
                        }
                        else {
                          DAT_00e2a5 = 10;
                          uVar1 = DAT_00fd7c;
                          bVar3 = DAT_00e2a5;
                          DAT_00e2a5 = bVar3 | (byte)((uVar1 >> 0xf) << 5);
                          uVar1 = DAT_00fd7c;
                          uVar5 = DAT_00fd7c;
                          bVar3 = DAT_00e2a5;
                          DAT_00e2a5 = bVar3 | (byte)(((uVar1 & 0x800) >> 0xb) << 6) |
                                               (byte)(((uVar5 & 0x1000) >> 0xc) << 7);
                          uVar2 = DAT_00e2ce;
                          DAT_00e2a6 = uVar2;
                          uVar2 = DAT_00e260;
                          DAT_00e2a7 = uVar2;
                          uVar2 = DAT_00e474._1_1_;
                          DAT_00e2a8 = uVar2;
                        }
                      }
                      else {
                        DAT_00e2a5 = 9;
                        uVar1 = DAT_00fd7c;
                        bVar3 = DAT_00e2a5;
                        DAT_00e2a5 = bVar3 | (byte)((uVar1 >> 0xf) << 5);
                        uVar1 = DAT_00fd7c;
                        bVar3 = DAT_00e2a5;
                        DAT_00e2a5 = bVar3 | (byte)(((uVar1 & 0x800) >> 0xb) << 6);
                        uVar1 = DAT_00fd7c;
                        bVar3 = DAT_00e2a5;
                        DAT_00e2a5 = bVar3 | (byte)(((uVar1 & 0x1000) >> 0xc) << 7);
                        uVar1 = DAT_00f6e4;
                        DAT_00e2a6 = (char)(uVar1 >> 6);
                        uVar2 = DAT_00e25e;
                        DAT_00e2a7 = uVar2;
                        uVar2 = DAT_00e25f;
                        DAT_00e2a8 = uVar2;
                      }
                    }
                    else {
                      DAT_00e2a5 = 8;
                      uVar1 = DAT_00fd60;
                      bVar3 = DAT_00e2a5;
                      DAT_00e2a5 = bVar3 | (byte)(((uVar1 & 0x200) >> 9) << 5);
                      uVar1 = DAT_00fd64;
                      bVar3 = DAT_00e2a5;
                      DAT_00e2a5 = bVar3 | (byte)(((uVar1 & 0x400) >> 10) << 6);
                      uVar1 = DAT_00c946;
                      bVar3 = DAT_00e2a5;
                      DAT_00e2a5 = bVar3 | (byte)((uVar1 >> 1 & 1) << 7);
                      uVar2 = DAT_00e2d7;
                      DAT_00e2a6 = uVar2;
                      uVar2 = DAT_00d206._1_1_;
                      DAT_00e2a7 = uVar2;
                      uVar1 = DAT_00c94c;
                      DAT_00e2a8 = (char)(uVar1 >> 2);
                    }
                  }
                  else {
                    DAT_00e2a5 = 7;
                    uVar2 = DAT_00e2ce;
                    DAT_00e2a6 = uVar2;
                    uVar2 = DAT_00d444._1_1_;
                    DAT_00e2a7 = uVar2;
                    uVar2 = DAT_00d446._1_1_;
                    DAT_00e2a8 = uVar2;
                  }
                }
                else {
                  DAT_00e2a5 = 6;
                  uVar1 = DAT_00fd82;
                  bVar3 = DAT_00e2a5;
                  DAT_00e2a5 = bVar3 | (byte)(((uVar1 & 2) >> 1) << 5);
                  uVar2 = DAT_00e364;
                  DAT_00e2a6 = uVar2;
                  uVar2 = DAT_00d44c._1_1_;
                  DAT_00e2a7 = uVar2;
                  uVar2 = DAT_00d450._1_1_;
                  DAT_00e2a8 = uVar2;
                }
              }
              else {
                DAT_00e2a5 = 5;
                uVar1 = DAT_00fd80;
                bVar3 = DAT_00e2a5;
                DAT_00e2a5 = bVar3 | (byte)((uVar1 >> 0xf) << 5);
                uVar1 = DAT_00fd14;
                bVar3 = DAT_00e2a5;
                DAT_00e2a5 = bVar3 | (byte)((uVar1 >> 0xf) << 6);
                uVar2 = DAT_00e2ce;
                DAT_00e2a6 = uVar2;
                uVar2 = DAT_00d440._1_1_;
                DAT_00e2a7 = uVar2;
                uVar2 = DAT_00e305;
                DAT_00e2a8 = uVar2;
              }
            }
            else {
              DAT_00e2a5 = 4;
              uVar5 = DAT_00fd3c;
              uVar6 = DAT_00fd3c;
              uVar1 = DAT_00fd30;
              bVar3 = DAT_00e2a5;
              DAT_00e2a5 = bVar3 | (byte)(((uVar5 & 4) >> 2) << 5) |
                                   (byte)(((uVar6 & 0x4000) >> 0xe) << 6) |
                                   (byte)(((uVar1 & 0x400) >> 10) << 7);
              uVar2 = DAT_00e36a;
              DAT_00e2a6 = uVar2;
              uVar2 = DAT_00d42a._1_1_;
              DAT_00e2a7 = uVar2;
              uVar2 = DAT_00d42e._1_1_;
              DAT_00e2a8 = uVar2;
            }
          }
          else {
            DAT_00e2a5 = 3;
            uVar5 = DAT_00fd3c;
            uVar6 = DAT_00fd3c;
            uVar1 = DAT_00fd30;
            bVar3 = DAT_00e2a5;
            DAT_00e2a5 = bVar3 | (byte)(((uVar5 & 8) >> 3) << 5) |
                                 (byte)(((uVar6 & 0x4000) >> 0xe) << 6) |
                                 (byte)(((uVar1 & 0x400) >> 10) << 7);
            uVar2 = DAT_00e367;
            DAT_00e2a6 = uVar2;
            uVar2 = DAT_00d428._1_1_;
            DAT_00e2a7 = uVar2;
            uVar2 = DAT_00d42c._1_1_;
            DAT_00e2a8 = uVar2;
          }
        }
        else {
          DAT_00e2a5 = 2;
          uVar1 = DAT_00fd58;
          bVar3 = DAT_00e2a5;
          DAT_00e2a5 = bVar3 | (byte)((uVar1 >> 0xf) << 5);
          uVar2 = DAT_00e2c0;
          DAT_00e2a6 = uVar2;
          uVar2 = DAT_00e118;
          DAT_00e2a8 = uVar2;
        }
      }
      else {
        DAT_00e2a5 = 1;
        uVar1 = DAT_00fd58;
        bVar3 = DAT_00e2a5;
        DAT_00e2a5 = bVar3 | (byte)((uVar1 >> 0xf) << 5);
        uVar2 = DAT_00e3d0;
        DAT_00e2a6 = uVar2;
        uVar2 = DAT_00e3ce;
        DAT_00e2a7 = uVar2;
        uVar2 = DAT_00e382;
        DAT_00e2a8 = uVar2;
      }
    }
    DAT_00e48a = 0x78;
  }
  uVar4 = DAT_00e48a;
  FUN_0ae4fc(0x23,uVar4,1);
  uVar5 = PSW;
  uVar1 = DAT_00fd58;
  DAT_00fd58 = uVar1 & 0xfbff | ((uVar5 & 0x40) >> 6) << 10;
  uVar1 = DAT_00fd58;
  if ((uVar1 & 0x8000) == 0) {
    DAT_00e48a = 0;
    DAT_00e2aa = DAT_003f23;
  }
  else {
    DAT_00e48a = 0x10;
    uVar1 = DAT_00fd84;
    if ((uVar1 & 0x10) == 0) {
      DAT_00e48a = 0x90;
      cVar11 = DAT_00e2aa;
      if (cVar11 == '\0') {
        DAT_00e48a = 0xb0;
      }
      else {
        cVar11 = DAT_00e2aa;
        DAT_00e2aa = cVar11 + -1;
      }
    }
    else {
      DAT_00e48a = 0x78;
    }
  }
  uVar4 = DAT_00e48a;
  FUN_0ae4fc(0x24,uVar4,1);
  uVar5 = PSW;
  uVar1 = DAT_00fd58;
  DAT_00fd58 = uVar1 & 0xf7ff | ((uVar5 & 0x40) >> 6) << 0xb;
  DAT_00e48a = 0x10;
  cVar11 = DAT_00e7b8;
  if (cVar11 == -0x5b) {
    uVar1 = DAT_00fd58;
    if ((uVar1 & 0x2000) == 0) {
      FUN_09aac4((short)&DAT_00e7b8,(short)&UNK_00e7bd,0);
    }
    uVar1 = DAT_00e48a;
    DAT_00e48a = uVar1 | 0x68;
  }
  else {
    uVar1 = DAT_00fd5c;
    if ((uVar1 & 8) != 0) {
      uVar2 = DAT_00e2ce;
      FUN_09aac4((short)&UNK_00e7b4,(short)&UNK_00e7b9,uVar2);
      FUN_09aac4((short)&UNK_00e7b5,(short)&UNK_00e7ba,DAT_00f54a);
      uVar1 = DAT_00fd58;
      uVar7 = DAT_00fd84;
      uVar6 = DAT_00fd78;
      uVar5 = DAT_00fd60;
      uVar10 = DAT_00fd92;
      cVar11 = DAT_00e2e1;
      uVar8 = DAT_00fd84;
      uVar9 = DAT_00fd84;
      FUN_09aac4((short)&UNK_00e7b6,(short)&UNK_00e7bb,
                 (byte)((uVar7 & 0x10) >> 4) | (byte)(((uVar1 & 0x2000) >> 0xd) << 1) |
                 (byte)(((uVar6 & 0x800) >> 0xb) << 2) | (byte)(((uVar5 & 0x200) >> 9) << 3) |
                 (byte)(((uVar10 & 0x4000) >> 0xe) << 4) | (cVar11 == '\0') << 5 |
                 (byte)(((uVar8 & 0x400) >> 10) << 6) | (byte)(((uVar9 & 0x1000) >> 0xc) << 7));
      uVar1 = DAT_00fd18;
      uVar4 = DAT_00fd84;
      uVar5 = DAT_00fd5c;
      uVar6 = DAT_00fd84;
      if (((uVar6 & 0x20) == 0) && (uVar6 = DAT_00fd84, (uVar6 & 0x40) == 0)) {
        cVar11 = '\0';
      }
      else {
        cVar11 = '\x01';
      }
      uVar8 = DAT_00fd64;
      uVar6 = DAT_00fd52;
      uVar7 = DAT_00fd52;
      FUN_09aac4((short)&UNK_00e7b7,(short)&UNK_00e7bc,
                 ((byte)((ushort)uVar4 >> 8) & 8) >> 3 | (byte)(((uVar1 & 0x4000) >> 0xe) << 1) |
                 (byte)(((uVar5 & 0x10) >> 4) << 2) | cVar11 << 3 |
                 (byte)(((uVar8 & 0x2000) >> 0xd) << 4) | (byte)(((uVar6 & 8) >> 3) << 5) |
                 (byte)(((uVar7 & 4) >> 2) << 6));
      FUN_09aac4((short)&DAT_00e7b8,(short)&UNK_00e7bd,0xa5);
    }
    uVar1 = DAT_00fd58;
    if ((uVar1 & 0x1000) == 0) {
      cVar11 = DAT_00e2ab;
      if (cVar11 == '\0') {
        uVar1 = DAT_00e48a;
        DAT_00e48a = uVar1 | 0x20;
      }
      else {
        cVar11 = DAT_00e2ab;
        DAT_00e2ab = cVar11 + -1;
      }
    }
    else {
      uVar1 = DAT_00e48a;
      DAT_00e48a = uVar1 | 0x68;
    }
  }
  uVar4 = DAT_00e48a;
  FUN_0ae4fc(0x25,uVar4,1);
  uVar4 = DAT_00fd58;
  uVar5 = PSW;
  uVar1 = DAT_00fd58;
  DAT_00fd58 = uVar1 & 0xefff | ((uVar5 & 0x40) >> 6) << 0xc;
  return;
}


/* ---- disassembly ----
094b90  mov [-r0],r6
094b92  mov 0xe48a,0xff1c
094b96  mov r4,#0x10
094b9a  mov 0xe48a,r4
094b9e  jb 0xfd18.0xe,0x094bd2
094ba2  jb 0xfd5c.0x4,0x094bd2
094ba6  jb 0xfd84.0x5,0x094bd2
094baa  jb 0xfd84.0x6,0x094bd2
094bae  jb 0xfd84.0xa,0x094bd2
094bb2  jb 0xfd84.0xc,0x094bd2
094bb6  jb 0xfd84.0xb,0x094bd2
094bba  jb 0xfd64.0xd,0x094bd2
094bbe  jb 0xfd52.0x3,0x094bd2
094bc2  jb 0xfd52.0x2,0x094bd2
094bc6  jb 0xfd22.0x0,0x094bd2
094bca  jb 0xfd2c.0xb,0x094bd2
094bce  jmpa cc_UC,0x094ec2
094bd2  LAB_094bd2: jnb 0xfd58.0xa,0x094bda
094bd6  jmpa cc_UC,0x094eb8
094bda  LAB_094bda: jnb 0xfd18.0xe,0x094c0c
094bde  movb RL4,#0x1
094be0  movb 0xe2a5,RL4
094be4  mov r4,#0x0
094be6  bmov r4.0x0,0xfd58.0xf
094bea  shl r4,#0x5
094bec  orb 0xe2a5,RL4
094bf0  movb RL4,0xe3d0
094bf4  movb 0xe2a6,RL4
094bf8  movb RL5,0xe3ce
094bfc  movb 0xe2a7,RL5
094c00  movb RL3,0xe382
094c04  movb 0xe2a8,RL3
094c08  jmpa cc_UC,0x094eb8
094c0c  LAB_094c0c: jnb 0xfd5c.0x4,0x094c36
094c10  movb RL4,#0x2
094c12  movb 0xe2a5,RL4
094c16  mov r4,#0x0
094c18  bmov r4.0x0,0xfd58.0xf
094c1c  shl r4,#0x5
094c1e  orb 0xe2a5,RL4
094c22  movb RL4,0xe2c0
094c26  movb 0xe2a6,RL4
094c2a  movb RL5,0xe118
094c2e  movb 0xe2a8,RL5
094c32  jmpa cc_UC,0x094eb8
094c36  LAB_094c36: jnb 0xfd84.0x5,0x094c7c
094c3a  movb RL4,#0x3
094c3c  movb 0xe2a5,RL4
094c40  mov r4,#0x0
094c42  bmov r4.0x0,0xfd3c.0x3
094c46  shl r4,#0x5
094c48  mov r5,#0x0
094c4a  bmov r5.0x0,0xfd3c.0xe
094c4e  shl r5,#0x6
094c50  orb RL4,RL5
094c52  mov r5,#0x0
094c54  bmov r5.0x0,0xfd30.0xa
094c58  shl r5,#0x7
094c5a  orb RL4,RL5
094c5c  orb 0xe2a5,RL4
094c60  movb RL4,0xe367
094c64  movb 0xe2a6,RL4
094c68  movb RL5,0xd429
094c6c  movb 0xe2a7,RL5
094c70  movb RL3,0xd42d
094c74  movb 0xe2a8,RL3
094c78  jmpa cc_UC,0x094eb8
094c7c  LAB_094c7c: jnb 0xfd84.0x6,0x094cc2
094c80  movb RL4,#0x4
094c82  movb 0xe2a5,RL4
094c86  mov r4,#0x0
094c88  bmov r4.0x0,0xfd3c.0x2
094c8c  shl r4,#0x5
094c8e  mov r5,#0x0
094c90  bmov r5.0x0,0xfd3c.0xe
094c94  shl r5,#0x6
094c96  orb RL4,RL5
094c98  mov r5,#0x0
094c9a  bmov r5.0x0,0xfd30.0xa
094c9e  shl r5,#0x7
094ca0  orb RL4,RL5
094ca2  orb 0xe2a5,RL4
094ca6  movb RL4,0xe36a
094caa  movb 0xe2a6,RL4
094cae  movb RL5,0xd42b
094cb2  movb 0xe2a7,RL5
094cb6  movb RL3,0xd42f
094cba  movb 0xe2a8,RL3
094cbe  jmpa cc_UC,0x094eb8
094cc2  LAB_094cc2: jnb 0xfd84.0xa,0x094d00
094cc6  movb RL4,#0x5
094cc8  movb 0xe2a5,RL4
094ccc  mov r4,#0x0
094cce  bmov r4.0x0,0xfd80.0xf
094cd2  shl r4,#0x5
094cd4  orb 0xe2a5,RL4
094cd8  mov r4,#0x0
094cda  bmov r4.0x0,0xfd14.0xf
094cde  shl r4,#0x6
094ce0  orb 0xe2a5,RL4
094ce4  movb RL4,0xe2ce
094ce8  movb 0xe2a6,RL4
094cec  movb RL5,0xd441
094cf0  movb 0xe2a7,RL5
094cf4  movb RL3,0xe305
094cf8  movb 0xe2a8,RL3
094cfc  jmpa cc_UC,0x094eb8
094d00  LAB_094d00: jnb 0xfd84.0xc,0x094d32
094d04  movb RL4,#0x6
094d06  movb 0xe2a5,RL4
094d0a  mov r4,#0x0
094d0c  bmov r4.0x0,0xfd82.0x1
094d10  shl r4,#0x5
094d12  orb 0xe2a5,RL4
094d16  movb RL4,0xe364
094d1a  movb 0xe2a6,RL4
094d1e  movb RL5,0xd44d
094d22  movb 0xe2a7,RL5
094d26  movb RL3,0xd451
094d2a  movb 0xe2a8,RL3
094d2e  jmpa cc_UC,0x094eb8
094d32  LAB_094d32: jnb 0xfd84.0xb,0x094d58
094d36  movb RL4,#0x7
094d38  movb 0xe2a5,RL4
094d3c  movb RL5,0xe2ce
094d40  movb 0xe2a6,RL5
094d44  movb RL3,0xd445
094d48  movb 0xe2a7,RL3
094d4c  movb RL2,0xd447
094d50  movb 0xe2a8,RL2
094d54  jmpa cc_UC,0x094eb8
094d58  LAB_094d58: jnb 0xfd64.0xd,0x094da6
094d5c  movb RL4,#0x8
094d5e  movb 0xe2a5,RL4
094d62  mov r4,#0x0
094d64  bmov r4.0x0,0xfd60.0x9
094d68  shl r4,#0x5
094d6a  orb 0xe2a5,RL4
094d6e  mov r4,#0x0
094d70  bmov r4.0x0,0xfd64.0xa
094d74  shl r4,#0x6
094d76  orb 0xe2a5,RL4
094d7a  mov r4,0xc946
094d7e  shr r4,#0x1
094d80  and r4,#0x1
094d82  shl r4,#0x7
094d84  orb 0xe2a5,RL4
094d88  movb RL4,0xe2d7
094d8c  movb 0xe2a6,RL4
094d90  movb RL5,0xd207
094d94  movb 0xe2a7,RL5
094d98  mov r4,0xc94c
094d9c  shr r4,#0x2
094d9e  movb 0xe2a8,RL4
094da2  jmpa cc_UC,0x094eb8
094da6  LAB_094da6: jnb 0xfd52.0x3,0x094df0
094daa  movb RL4,#0x9
094dac  movb 0xe2a5,RL4
094db0  mov r4,#0x0
094db2  bmov r4.0x0,0xfd7c.0xf
094db6  shl r4,#0x5
094db8  orb 0xe2a5,RL4
094dbc  mov r4,#0x0
094dbe  bmov r4.0x0,0xfd7c.0xb
094dc2  shl r4,#0x6
094dc4  orb 0xe2a5,RL4
094dc8  mov r4,#0x0
094dca  bmov r4.0x0,0xfd7c.0xc
094dce  shl r4,#0x7
094dd0  orb 0xe2a5,RL4
094dd4  mov r4,0xf6e4
094dd8  shr r4,#0x6
094dda  movb 0xe2a6,RL4
094dde  movb RL5,0xe25e
094de2  movb 0xe2a7,RL5
094de6  movb RL3,0xe25f
094dea  movb 0xe2a8,RL3
094dee  jmpr cc_UC,0x094eb8
094df0  LAB_094df0: jnb 0xfd52.0x2,0x094e36
094df4  movb RL4,#0xa
094df6  movb 0xe2a5,RL4
094dfa  mov r4,#0x0
094dfc  bmov r4.0x0,0xfd7c.0xf
094e00  shl r4,#0x5
094e02  orb 0xe2a5,RL4
094e06  mov r4,#0x0
094e08  bmov r4.0x0,0xfd7c.0xb
094e0c  shl r4,#0x6
094e0e  mov r5,#0x0
094e10  bmov r5.0x0,0xfd7c.0xc
094e14  shl r5,#0x7
094e16  orb RL4,RL5
094e18  orb 0xe2a5,RL4
094e1c  movb RL4,0xe2ce
094e20  movb 0xe2a6,RL4
094e24  movb RL5,0xe260
094e28  movb 0xe2a7,RL5
094e2c  movb RL3,0xe475
094e30  movb 0xe2a8,RL3
094e34  jmpr cc_UC,0x094eb8
094e36  LAB_094e36: jnb 0xfd22.0x0,0x094e7e
094e3a  movb RL4,#0xb
094e3c  movb 0xe2a5,RL4
094e40  mov r4,#0x0
094e42  bmov r4.0x0,0xfd84.0xd
094e46  shl r4,#0x5
094e48  orb 0xe2a5,RL4
094e4c  mov r4,#0x0
094e4e  bmov r4.0x0,0xfd84.0xe
094e52  shl r4,#0x6
094e54  orb 0xe2a5,RL4
094e58  mov r4,#0x0
094e5a  bmov r4.0x0,0xfd84.0xf
094e5e  shl r4,#0x7
094e60  orb 0xe2a5,RL4
094e64  movb RL4,0xe095
094e68  movb 0xe2a6,RL4
094e6c  movb RL5,0xe096
094e70  movb 0xe2a7,RL5
094e74  movb RL3,0xe382
094e78  movb 0xe2a8,RL3
094e7c  jmpr cc_UC,0x094eb8
094e7e  LAB_094e7e: jnb 0xfd2c.0xb,0x094eb8
094e82  movb RL4,#0xc
094e84  movb 0xe2a5,RL4
094e88  mov r4,#0x0
094e8a  bmov r4.0x0,0xfd5a.0x0
094e8e  shl r4,#0x5
094e90  orb 0xe2a5,RL4
094e94  mov r4,#0x0
094e96  bmov r4.0x0,0xfd6e.0x3
094e9a  shl r4,#0x6
094e9c  orb 0xe2a5,RL4
094ea0  movb RL4,0xe39e
094ea4  movb 0xe2a6,RL4
094ea8  movb RL5,0xe0f3
094eac  movb 0xe2a7,RL5
094eb0  movb RL3,0xe0f2
094eb4  movb 0xe2a8,RL3
094eb8  LAB_094eb8: mov r4,#0x78
094ebc  mov 0xe48a,r4
094ec0  jmpr cc_UC,0x094ee0
094ec2  LAB_094ec2: mov r4,#0x90
094ec6  mov 0xe48a,r4
094eca  movb RL4,0xe2a9
094ece  cmpb RL4,#0x0
094ed0  jmpr cc_NE,0x094edc
094ed2  mov r4,#0xb0
094ed6  mov 0xe48a,r4
094eda  jmpr cc_UC,0x094ee0
094edc  LAB_094edc: addb 0xe2a9,0xff1e
094ee0  LAB_094ee0: mov r12,#0x23
094ee4  mov r13,0xe48a
094ee8  mov r14,#0x1
094eea  calls 0x0ae4fc
094eee  bmov 0xfd58.0xa,0xff10.0x6
094ef2  jnb 0xfd58.0xf,0x094f2c
094ef6  mov r4,#0x10
094efa  mov 0xe48a,r4
094efe  jnb 0xfd84.0x4,0x094f0c
094f02  mov r5,#0x78
094f06  mov 0xe48a,r5
094f0a  jmpr cc_UC,0x094f38
094f0c  LAB_094f0c: mov r4,#0x90
094f10  mov 0xe48a,r4
094f14  movb RL4,0xe2aa
094f18  cmpb RL4,#0x0
094f1a  jmpr cc_NE,0x094f26
094f1c  mov r4,#0xb0
094f20  mov 0xe48a,r4
094f24  jmpr cc_UC,0x094f38
094f26  LAB_094f26: addb 0xe2aa,0xff1e
094f2a  jmpr cc_UC,0x094f38
094f2c  LAB_094f2c: mov 0xe48a,0xff1c
094f30  movb RL4,0x3f23
094f34  movb 0xe2aa,RL4
094f38  LAB_094f38: mov r12,#0x24
094f3c  mov r13,0xe48a
094f40  mov r14,#0x1
094f42  calls 0x0ae4fc
094f46  bmov 0xfd58.0xb,0xff10.0x6
094f4a  mov r4,#0x10
094f4e  mov 0xe48a,r4
094f52  movb RL4,0xe7b8
094f56  cmpb RL4,#0xa5
094f5a  jmpr cc_NE,0x094f7a
094f5c  jb 0xfd58.0xd,0x094f6e
094f60  mov r12,#0xe7b8
094f64  mov r13,#0xe7bd
094f68  mov r14,#0x0
094f6a  calls 0x09aac4
094f6e  LAB_094f6e: mov r4,#0x68
094f72  or 0xe48a,r4
094f76  jmpa cc_UC,0x0950a2
094f7a  LAB_094f7a: jb 0xfd5c.0x3,0x094f82
094f7e  jmpa cc_UC,0x09507e
094f82  LAB_094f82: mov r12,#0xe7b4
094f86  mov r13,#0xe7b9
094f8a  movbz r14,0xe2ce
094f8e  calls 0x09aac4
094f92  mov r12,#0xe7b5
094f96  mov r13,#0xe7ba
094f9a  movbz r14,0xf54a
094f9e  calls 0x09aac4
094fa2  movb RL6,#0x0
094fa4  mov r4,#0x0
094fa6  bmov r4.0x0,0xfd58.0xd
094faa  shl r4,#0x1
094fac  movb RL5,#0x0
094fae  bmov r5.0x0,0xfd84.0x4
094fb2  orb RL5,RL4
094fb4  mov r4,#0x0
094fb6  bmov r4.0x0,0xfd78.0xb
094fba  shl r4,#0x2
094fbc  orb RL5,RL4
094fbe  mov r4,#0x0
094fc0  bmov r4.0x0,0xfd60.0x9
094fc4  shl r4,#0x3
094fc6  orb RL5,RL4
094fc8  mov r4,#0x0
094fca  bmov r4.0x0,0xfd92.0xe
094fce  shl r4,#0x4
094fd0  orb RL5,RL4
094fd2  movb RL4,0xe2e1
094fd6  cmpb RL4,#0x0
094fd8  jmpr cc_NE,0x094fe0
094fda  jmpr cc_UC,0x094fdc
094fdc  LAB_094fdc: mov r4,#0x1
094fde  jmpr cc_UC,0x094fe2
094fe0  LAB_094fe0: mov r4,#0x0
094fe2  LAB_094fe2: shl r4,#0x5
094fe4  orb RL5,RL4
094fe6  mov r4,#0x0
094fe8  bmov r4.0x0,0xfd84.0xa
094fec  shl r4,#0x6
094fee  orb RL5,RL4
094ff0  mov r4,#0x0
094ff2  bmov r4.0x0,0xfd84.0xc
094ff6  shl r4,#0x7
094ff8  orb RL5,RL4
094ffa  orb RL6,RL5
094ffc  mov r12,#0xe7b6
095000  mov r13,#0xe7bb
095004  movbz r14,RL6
095006  calls 0x09aac4
09500a  movb RL6,#0x0
09500c  mov r4,#0x0
09500e  bmov r4.0x0,0xfd18.0xe
095012  shl r4,#0x1
095014  movb RL5,#0x0
095016  bmov r5.0x0,0xfd84.0xb
09501a  orb RL5,RL4
09501c  mov r4,#0x0
09501e  bmov r4.0x0,0xfd5c.0x4
095022  shl r4,#0x2
095024  orb RL5,RL4
095026  mov [-r0],r5
095028  jb 0xfd84.0x5,0x095034
09502c  jmpr cc_UC,0x09502e
09502e  LAB_09502e: jb 0xfd84.0x6,0x095034
095032  jmpr cc_UC,0x095038
095034  LAB_095034: mov r4,#0x1
095036  jmpr cc_UC,0x09503a
095038  LAB_095038: mov r4,#0x0
09503a  LAB_09503a: shl r4,#0x3
09503c  mov r5,[r0+]
09503e  orb RL5,RL4
095040  mov r4,#0x0
095042  bmov r4.0x0,0xfd64.0xd
095046  shl r4,#0x4
095048  orb RL5,RL4
09504a  mov r4,#0x0
09504c  bmov r4.0x0,0xfd52.0x3
095050  shl r4,#0x5
095052  orb RL5,RL4
095054  mov r4,#0x0
095056  bmov r4.0x0,0xfd52.0x2
09505a  shl r4,#0x6
09505c  orb RL5,RL4
09505e  orb RL6,RL5
095060  mov r12,#0xe7b7
095064  mov r13,#0xe7bc
095068  movbz r14,RL6
09506a  calls 0x09aac4
09506e  mov r12,#0xe7b8
095072  mov r13,#0xe7bd
095076  mov r14,#0xa5
09507a  calls 0x09aac4
09507e  LAB_09507e: jnb 0xfd58.0xc,0x09508c
095082  mov r4,#0x68
095086  or 0xe48a,r4
09508a  jmpr cc_UC,0x0950a2
09508c  LAB_09508c: movb RL4,0xe2ab
095090  cmpb RL4,#0x0
095092  jmpr cc_NE,0x09509e
095094  mov r4,#0x20
095098  or 0xe48a,r4
09509c  jmpr cc_UC,0x0950a2
09509e  LAB_09509e: addb 0xe2ab,0xff1e
0950a2  LAB_0950a2: mov r12,#0x25
0950a6  mov r13,0xe48a
0950aa  mov r14,#0x1
0950ac  calls 0x0ae4fc
0950b0  bmov 0xfd58.0xc,0xff10.0x6
0950b4  mov r6,[r0+]
0950b6  rets
*/
