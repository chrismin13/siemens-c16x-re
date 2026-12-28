// diag_svc_27 @ 0ada2c  (894 bytes)

/* $27 security access: levels/seed/key constants in boot block 0x0049C/0x0049E/0x004A0, 27 A9 / 27
   AA variants, attempts 0xF3BB, lockout 0xF3BA (NRC 37/35/22/12) */

void diag_svc_27(void)

{
  ushort uVar1;
  byte bVar2;
  ushort uVar3;
  
  if ((DAT_00fd02 & 0x400) == 0) {
    DAT_00fd02 = DAT_00fd02 | 0x400;
    DAT_00f604 = DAT_00f42e;
  }
  if ((DAT_00f3ba & 4) == 0) {
    v_diag_nrc = 0x37;
    return;
  }
  if ((*(byte *)((uint3)((ushort)v_diag_req_ptr & 0x3fff) + 0x70000) & 1) != 0) {
    if (v_diag_len != 2) {
      if (DAT_09004c == -0x58) {
        DAT_00f446 = 0xff;
        v_diag_nrc = 0x79;
        return;
      }
      DAT_00f446 = 0xff;
      v_diag_nrc = 0x12;
      return;
    }
    DAT_00f447 = 0;
    if ((DAT_003d00 != -1) || (DAT_003fbe != -1)) {
      DAT_00f446 = 0xff;
      v_diag_nrc = 0x22;
      if (*(char *)((uint3)((ushort)v_diag_req_ptr & 0x3fff) + 0x70000) == -0x57) {
        DAT_00fd2a = DAT_00fd2a | 4;
        *(undefined1 *)((uint3)((ushort)v_diag_req_ptr & 0x3fff) + 0x70000) = 1;
      }
      else {
        DAT_00fd2a = DAT_00fd2a & 0xfffb;
      }
      DAT_00f448 = 0;
      while (*(char *)(uint3)(DAT_00f448 + 0x49c) != *v_diag_req_ptr) {
        DAT_00f448 = DAT_00f448 + 1;
        if (1 < DAT_00f448) {
          return;
        }
      }
      DAT_00f446 = *(char *)((uint3)((ushort)v_diag_req_ptr & 0x3fff) + 0x70000);
      if ((((DAT_00fd14 & 0x400) == 0) && (DAT_00f446 == DAT_00049c)) && (DAT_00f449 != -0x56)) {
        return;
      }
      if (((ushort)v_diag_sec_state & 2 << (ushort)DAT_00f448) == 0) {
        DAT_00f447 = *(byte *)(uint3)(DAT_00f448 + 0x49e);
        v_diag_len = (ushort)DAT_00f447;
        if ((DAT_00fd2a & 4) == 0) {
          uVar1 = *(ushort *)(uint3)((ushort)DAT_00f448 * 2 + 0x4a0);
          uVar3 = 0;
          if (DAT_00f447 != 0) {
            do {
              *(undefined1 *)((uint3)((ushort)(v_diag_req_ptr + uVar3 + 1) & 0x3fff) + 0x70000) =
                   *(undefined1 *)
                    ((uint3)((uVar1 & 0x3fff) + uVar3) + (uint3)(uVar1 >> 0xe) * 0x4000);
              uVar3 = uVar3 + 1;
            } while (uVar3 < DAT_00f447);
          }
        }
        else {
          v_diag_len = 0;
          DAT_00f447 = 0;
        }
        v_diag_len = v_diag_len + 2;
        v_diag_nrc = 0;
        return;
      }
      bVar2 = (byte)(2 << (ushort)DAT_00f448);
      v_diag_sec_state = bVar2 | 1;
      if ((DAT_003d00 == -1) || (v_prog_counter != '\0')) {
        v_diag_sec_state = bVar2 | 5;
        DAT_00f454 = 2;
      }
      if (DAT_003fbe == -1) {
        v_diag_sec_state = v_diag_sec_state | 2;
      }
    }
    *(undefined1 *)((uint3)((ushort)(v_diag_req_ptr + 1) & 0x3fff) + 0x70000) = 0;
    *(undefined1 *)((uint3)((ushort)(v_diag_req_ptr + 2) & 0x3fff) + 0x70000) = 0;
    DAT_00f446 = 0;
    v_diag_len = 4;
    v_diag_nrc = 0;
    return;
  }
  if (*(char *)((uint3)((ushort)v_diag_req_ptr & 0x3fff) + 0x70000) == -0x56) {
    DAT_00fd2a = DAT_00fd2a | 4;
    DAT_00f447 = 4;
    DAT_00f446 = '\x01';
    DAT_00f448 = 1;
  }
  else {
    DAT_00fd2a = DAT_00fd2a & 0xfffb;
  }
  if ((DAT_00f447 + 2 == v_diag_len) && (3 < v_diag_len)) {
    if ((DAT_00f446 == '\0') || (((byte)(2 << (ushort)DAT_00f448) & v_diag_sec_state) != 0)) {
      *(undefined1 *)((uint3)((ushort)(v_diag_req_ptr + 1) & 0x3fff) + 0x70000) = 0x34;
      v_diag_len = 3;
      v_diag_nrc = 0;
      return;
    }
    if (DAT_00f446 != -1) {
      if ((DAT_00fd2a & 4) != 0) {
        DAT_00f446 = -0x57;
      }
      DAT_00f446 = DAT_00f446 + '\x01';
      if (*(char *)((uint3)((ushort)v_diag_req_ptr & 0x3fff) + 0x70000) == DAT_00f446) {
        if ((DAT_00fd2a & 4) != 0) {
          DAT_00f446 = '\x02';
        }
        v_diag_nrc = '\0';
        uVar1 = *(ushort *)(uint3)((ushort)DAT_00f448 * 2 + 0x4a0);
        uVar3 = 0;
        if (DAT_00f447 != 0) {
          do {
            if ((DAT_00fd2a & 4) == 0) {
              if (*(char *)((uint3)((uVar1 & 0x3fff) + uVar3 + DAT_00f447) +
                           (uint3)(uVar1 >> 0xe) * 0x4000) != v_diag_req_ptr[uVar3 + 1])
              goto LAB_0adce4;
            }
            else if ((ushort)*(byte *)((uint3)((ushort)(v_diag_req_ptr + uVar3 + 1) & 0x3fff) +
                                      0x70000) != (byte)DAT_00ccee + uVar3) {
LAB_0adce4:
              if (DAT_00f3bb == '\0') {
                DAT_00f3bb = '\x01';
              }
              else {
                DAT_00f3ba = 1;
              }
              v_diag_nrc = '5';
              break;
            }
            uVar3 = uVar3 + 1;
          } while (uVar3 < DAT_00f447);
        }
        if (v_diag_nrc == '\0') {
          bVar2 = (byte)(2 << (ushort)DAT_00f448);
          v_diag_sec_state = bVar2 | 1;
          if (DAT_003d00 == -1) {
            v_diag_sec_state = bVar2 | 5;
          }
          if (DAT_003fbe == -1) {
            v_diag_sec_state = v_diag_sec_state | 2;
          }
          DAT_00f446 = '\0';
          DAT_00f454 = 2;
          v_diag_len = 2;
        }
      }
      else if (DAT_09004c == -0x58) {
        v_diag_nrc = '3';
      }
      else {
        v_diag_nrc = '\"';
      }
      DAT_00f447 = 0;
      return;
    }
  }
  else {
    if (DAT_09004c == -0x58) {
      v_diag_nrc = 0x79;
      return;
    }
    if (DAT_00f447 != 0) {
      v_diag_nrc = 0x12;
      return;
    }
  }
  v_diag_nrc = 0x22;
  return;
}


/* ---- disassembly ----
0ada2c  jb 0xfd02.0xa,0x0ada3a
0ada30  bset 0xfd02.0xa
0ada32  mov r12,0xf42e
0ada36  mov 0xf604,r12
0ada3a  LAB_0ada3a: movb RL1,0xf3ba
0ada3e  jb r1.0x2,0x0ada4c
0ada42  movb RL2,#0x37
0ada46  movb 0xf435,RL2
0ada4a  rets
0ada4c  LAB_0ada4c: mov r12,0xf422
0ada50  movb RL1,[r12]
0ada52  jb r1.0x0,0x0ada5a
0ada56  jmpa cc_UC,0x0adbe8
0ada5a  LAB_0ada5a: mov r13,0xf428
0ada5e  cmp r13,#0x2
0ada60  jmpa cc_NE,0x0adbd4
0ada64  movb 0xf447,0xff1c
0ada68  extp 0x0, #0x1
0ada6c  movb RL1,0x3d00
0ada70  cmpb RL1,#0xff
0ada74  jmpr cc_NE,0x0ada86
0ada76  extp 0x0, #0x1
0ada7a  movb RL2,0x3fbe
0ada7e  cmpb RL2,#0xff
0ada82  jmpa cc_EQ,0x0adb36
0ada86  LAB_0ada86: movb 0xf446,0xff1e
0ada8a  movb RL1,#0x22
0ada8e  movb 0xf435,RL1
0ada92  mov r12,0xf422
0ada96  movb RL2,[r12]
0ada98  cmpb RL2,#0xa9
0ada9c  jmpr cc_NE,0x0adaa6
0ada9e  bset 0xfd2a.0x2
0adaa0  movb RL2,#0x1
0adaa2  movb [r12],RL2
0adaa4  jmpr cc_UC,0x0adaa8
0adaa6  LAB_0adaa6: bclr 0xfd2a.0x2
0adaa8  LAB_0adaa8: movb 0xf448,0xff1c
0adaac  LAB_0adaac: movbz r12,0xf448
0adab0  extp 0x0, #0x1
0adab4  movb RL1,[r12+#0x49c]
0adab8  mov r2,0xf422
0adabc  cmpb RL1,[r2]
0adabe  jmpa cc_NE,0x0adbc4
0adac2  movb 0xf446,[r2]
0adac6  jb 0xfd14.0xa,0x0adae4
0adaca  movb RL1,0xf446
0adace  extp 0x0, #0x1
0adad2  cmpb RL1,0x49c
0adad6  jmpr cc_NE,0x0adae4
0adad8  movb RL3,0xf449
0adadc  cmpb RL3,#0xaa
0adae0  jmpa cc_NE,0x0adda8
0adae4  LAB_0adae4: movbz r12,0xf448
0adae8  mov r13,#0x2
0adaea  shl r13,r12
0adaec  movbz r12,0xf433
0adaf0  and r12,r13
0adaf2  jmpr cc_EQ,0x0adb56
0adaf4  movbz r12,0xf448
0adaf8  mov r1,#0x2
0adafa  shl r1,r12
0adafc  bset r1.0x0
0adafe  movb 0xf433,RL1
0adb02  extp 0x0, #0x1
0adb06  movb RL2,0x3d00
0adb0a  cmpb RL2,#0xff
0adb0e  jmpr cc_EQ,0x0adb16
0adb10  movb RL3,0xc8a1
0adb14  jmpr cc_EQ,0x0adb22
0adb16  LAB_0adb16: movb RL1,#0x4
0adb18  orb 0xf433,RL1
0adb1c  movb RL2,#0x2
0adb1e  movb 0xf454,RL2
0adb22  LAB_0adb22: extp 0x0, #0x1
0adb26  movb RL1,0x3fbe
0adb2a  cmpb RL1,#0xff
0adb2e  jmpr cc_NE,0x0adb36
0adb30  movb RL2,#0x2
0adb32  orb 0xf433,RL2
0adb36  LAB_0adb36: movb RL1,#0x0
0adb38  mov r12,0xf422
0adb3c  movb [r12+#0x1],RL1
0adb40  mov r12,0xf422
0adb44  movb [r12+#0x2],RL1
0adb48  movb 0xf446,0xff1c
0adb4c  mov r12,#0x4
0adb4e  mov 0xf428,r12
0adb52  jmpa cc_UC,0x0adc4a
0adb56  LAB_0adb56: movbz r12,0xf448
0adb5a  extp 0x0, #0x1
0adb5e  movb RL1,[r12+#0x49e]
0adb62  movbz r12,RL1
0adb64  mov 0xf428,r12
0adb68  mov r1,r12
0adb6a  movb 0xf447,RL1
0adb6e  jb 0xfd2a.0x2,0x0adbb2
0adb72  movbz r15,0xf448
0adb76  shl r15,#0x1
0adb78  extp 0x0, #0x1
0adb7c  mov r2,[r15+#0x4a0]
0adb80  mov r13,r2
0adb82  mov r14,r13
0adb84  shr r14,#0xe
0adb86  and r13,#0x3fff
0adb8a  mov r12,#0x0
0adb8c  movbz r15,RL1
0adb8e  cmp r15,#0x0
0adb90  jmpr cc_ULE,0x0adbba
0adb92  LAB_0adb92: mov r15,r13
0adb94  mov r1,r14
0adb96  add r15,r12
0adb98  extp r1, #0x1
0adb9a  movb RL1,[r15]
0adb9c  mov r15,0xf422
0adba0  add r15,#0x1
0adba2  add r15,r12
0adba4  movb [r15],RL1
0adba6  add r12,#0x1
0adba8  movbz r15,0xf447
0adbac  cmp r12,r15
0adbae  jmpr cc_C,0x0adb92
0adbb0  jmpr cc_UC,0x0adbba
0adbb2  LAB_0adbb2: mov 0xf428,0xff1c
0adbb6  movb 0xf447,0xff1c
0adbba  LAB_0adbba: mov r12,#0x2
0adbbc  add 0xf428,r12
0adbc0  jmpa cc_UC,0x0adc4a
0adbc4  LAB_0adbc4: subb 0xf448,0xff1e
0adbc8  movb RL1,0xf448
0adbcc  cmpb RL1,#0x2
0adbce  jmpa cc_C,0x0adaac
0adbd2  rets
0adbd4  LAB_0adbd4: movb 0xf446,0xff1e
0adbd8  movb RL1,0x804c
0adbdc  cmpb RL1,#0xa8
0adbe0  jmpa cc_NE,0x0add96
0adbe4  jmpa cc_UC,0x0add86
0adbe8  LAB_0adbe8: mov r12,0xf422
0adbec  movb RL1,[r12]
0adbee  movbz r13,RL1
0adbf0  cmp r13,#0xaa
0adbf4  jmpr cc_NE,0x0adc0a
0adbf6  bset 0xfd2a.0x2
0adbf8  movb RL1,#0x4
0adbfa  movb 0xf447,RL1
0adbfe  movb RL2,#0x1
0adc00  movb 0xf446,RL2
0adc04  movb 0xf448,RL2
0adc08  jmpr cc_UC,0x0adc0c
0adc0a  LAB_0adc0a: bclr 0xfd2a.0x2
0adc0c  LAB_0adc0c: movbz r12,0xf447
0adc10  add r12,#0x2
0adc12  cmp r12,0xf428
0adc16  jmpa cc_NE,0x0add7c
0adc1a  mov r12,0xf428
0adc1e  cmp r12,#0x4
0adc20  jmpa cc_C,0x0add7c
0adc24  movb RL1,0xf446
0adc28  jmpr cc_EQ,0x0adc38
0adc2a  movbz r13,0xf448
0adc2e  mov r2,#0x2
0adc30  shl r2,r13
0adc32  andb RL2,0xf433
0adc36  jmpr cc_EQ,0x0adc50
0adc38  LAB_0adc38: movb RL1,#0x34
0adc3c  mov r12,0xf422
0adc40  movb [r12+#0x1],RL1
0adc44  mov r12,#0x3
0adc46  mov 0xf428,r12
0adc4a  LAB_0adc4a: movb 0xf435,0xff1c
0adc4e  rets
0adc50  LAB_0adc50: movb RL1,0xf446
0adc54  cmpb RL1,#0xff
0adc58  jmpa cc_EQ,0x0adda0
0adc5c  jnb 0xfd2a.0x2,0x0adc68
0adc60  movb RL2,#0xa9
0adc64  movb 0xf446,RL2
0adc68  LAB_0adc68: subb 0xf446,0xff1e
0adc6c  mov r12,0xf422
0adc70  movb RL1,[r12]
0adc72  cmpb RL1,0xf446
0adc76  jmpa cc_NE,0x0add5a
0adc7a  jnb 0xfd2a.0x2,0x0adc84
0adc7e  movb RL1,#0x2
0adc80  movb 0xf446,RL1
0adc84  LAB_0adc84: movb 0xf435,0xff1c
0adc88  movbz r12,0xf448
0adc8c  shl r12,#0x1
0adc8e  extp 0x0, #0x1
0adc92  mov r15,[r12+#0x4a0]
0adc96  mov r13,r15
0adc98  mov r14,r13
0adc9a  shr r14,#0xe
0adc9c  and r13,#0x3fff
0adca0  mov r12,#0x0
0adca2  movbz r15,0xf447
0adca6  cmp r15,#0x0
0adca8  jmpr cc_ULE,0x0add0c
0adcaa  LAB_0adcaa: jb 0xfd2a.0x2,0x0adcce
0adcae  movbz r15,0xf447
0adcb2  mov r1,r12
0adcb4  add r1,r15
0adcb6  mov r15,r13
0adcb8  mov r2,r14
0adcba  add r15,r1
0adcbc  extp r2, #0x1
0adcbe  movb RL1,[r15]
0adcc0  mov r2,0xf422
0adcc4  add r2,#0x1
0adcc6  add r2,r12
0adcc8  cmpb RL1,[r2]
0adcca  jmpr cc_EQ,0x0add02
0adccc  jmpr cc_UC,0x0adce4
0adcce  LAB_0adcce: mov r1,0xf422
0adcd2  add r1,#0x1
0adcd4  add r1,r12
0adcd6  movb RL1,[r1]
0adcd8  movbz r15,RL1
0adcda  movbz r1,0xccee
0adcde  add r1,r12
0adce0  cmp r15,r1
0adce2  jmpr cc_EQ,0x0add02
0adce4  LAB_0adce4: movbz r12,0xf3bb
0adce8  cmp r12,#0x1
0adcea  jmpr cc_SGE,0x0adcf2
0adcec  subb 0xf3bb,0xff1e
0adcf0  jmpr cc_UC,0x0adcf8
0adcf2  LAB_0adcf2: movb RL1,#0x1
0adcf4  movb 0xf3ba,RL1
0adcf8  LAB_0adcf8: movb RL1,#0x35
0adcfc  movb 0xf435,RL1
0add00  jmpr cc_UC,0x0add0c
0add02  LAB_0add02: add r12,#0x1
0add04  movbz r15,0xf447
0add08  cmp r12,r15
0add0a  jmpr cc_C,0x0adcaa
0add0c  LAB_0add0c: movb RL1,0xf435
0add10  jmpr cc_NE,0x0add76
0add12  movbz r12,0xf448
0add16  mov r2,#0x2
0add18  shl r2,r12
0add1a  bset r2.0x0
0add1c  movb 0xf433,RL2
0add20  extp 0x0, #0x1
0add24  movb RL3,0x3d00
0add28  cmpb RL3,#0xff
0add2c  jmpr cc_NE,0x0add34
0add2e  movb RL4,#0x4
0add30  orb 0xf433,RL4
0add34  LAB_0add34: extp 0x0, #0x1
0add38  movb RL1,0x3fbe
0add3c  cmpb RL1,#0xff
0add40  jmpr cc_NE,0x0add48
0add42  movb RL2,#0x2
0add44  orb 0xf433,RL2
0add48  LAB_0add48: movb 0xf446,0xff1c
0add4c  movb RL1,#0x2
0add4e  movb 0xf454,RL1
0add52  mov r12,#0x2
0add54  mov 0xf428,r12
0add58  jmpr cc_UC,0x0add76
0add5a  LAB_0add5a: movb RL1,0x804c
0add5e  cmpb RL1,#0xa8
0add62  jmpr cc_NE,0x0add6e
0add64  movb RL2,#0x33
0add68  movb 0xf435,RL2
0add6c  jmpr cc_UC,0x0add76
0add6e  LAB_0add6e: movb RL1,#0x22
0add72  movb 0xf435,RL1
0add76  LAB_0add76: movb 0xf447,0xff1c
0add7a  rets
0add7c  LAB_0add7c: movb RL1,0x804c
0add80  cmpb RL1,#0xa8
0add84  jmpr cc_NE,0x0add90
0add86  LAB_0add86: movb RL1,#0x79
0add8a  movb 0xf435,RL1
0add8e  rets
0add90  LAB_0add90: movb RL1,0xf447
0add94  jmpr cc_EQ,0x0adda0
0add96  LAB_0add96: movb RL1,#0x12
0add9a  movb 0xf435,RL1
0add9e  rets
0adda0  LAB_0adda0: movb RL1,#0x22
0adda4  movb 0xf435,RL1
0adda8  LAB_0adda8: rets
*/
