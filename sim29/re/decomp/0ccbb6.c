// thr_track_diag_5ms @ 0ccbb6  (296 bytes)

/* Task 0x1D (5 ms ETC): compares |0xF5B6-0x8000| vs 1D map 0x935E4(0xF3FB) (tightened in 7M51BGA
   1000 Hz TB) over 0xF1F00, reports DTC 0x28 via 0ae28c and sets 0xFD5A.4 */

void thr_track_diag_5ms(void)

{
  ushort uVar1;
  short sVar2;
  undefined2 uVar3;
  ushort uVar4;
  ushort uVar5;
  byte bVar6;
  
  uVar1 = v_thr_misf_flags;
  if (((uVar1 & 0x20) == 0) || (uVar1 = v_thr_misf_flags, (uVar1 & 0x40) == 0)) {
    bVar6 = 0;
    uVar1 = DAT_00ca80;
    if (((uVar1 & 0x80) == 0) &&
       (((((uVar1 = v_eng_state_flags, (uVar1 & 0x100) != 0 ||
           (uVar1 = DAT_00fdaa, (uVar1 & 0x4000) == 0)) ||
          (uVar1 = v_mon_state_flags, (uVar1 & 0x100) != 0)) ||
         ((uVar1 = DAT_00fd7a, (uVar1 & 0x200) != 0 || (uVar1 = DAT_00fd78, (uVar1 & 0x800) != 0))))
        || ((uVar1 = DAT_00fd92, (uVar1 & 0x4000) != 0 ||
            (uVar1 = v_thr_misf_flags, (uVar1 & 0x400) != 0)))))) {
      v_thr_track_deb_tmr = c_thr_track_deb;
    }
    else {
      bVar6 = 0x10;
      uVar1 = v_thr_pid_err + 0x8000;
      uVar4 = lib_map1d_u16_x8(0x75e4,DAT_00f3fb);
      uVar5 = uVar1;
      if ((short)uVar1 < 0) {
        uVar5 = -uVar1;
      }
      if (uVar4 < uVar5) {
        if ((short)uVar1 < 0) {
          uVar1 = v_mon_state_flags;
          if ((uVar1 & 0x20) != 0) {
            v_thr_track_deb_tmr = c_thr_track_deb;
            uVar1 = v_mon_state_flags;
            v_mon_state_flags = uVar1 & 0xffdf;
          }
        }
        else {
          uVar1 = v_mon_state_flags;
          if ((uVar1 & 0x20) == 0) {
            v_thr_track_deb_tmr = c_thr_track_deb;
            uVar1 = v_mon_state_flags;
            v_mon_state_flags = uVar1 | 0x20;
          }
        }
        sVar2 = v_thr_track_deb_tmr;
        if (sVar2 == 0) {
          bVar6 = 0x11;
        }
        else {
          sVar2 = v_thr_track_deb_tmr;
          v_thr_track_deb_tmr = sVar2 + -1;
        }
      }
      else {
        v_thr_track_deb_tmr = c_thr_track_deb;
        bVar6 = 0x10;
      }
    }
    sVar2 = (short)(bVar6 & 0x10) >> 4;
    *(ushort *)((uint3)((ushort)PTR_DAT_0924ac & 0x3fff) + 0xf0000) =
         *(ushort *)((uint3)((ushort)PTR_DAT_0924ac & 0x3fff) + 0xf0000) & 0xffef | sVar2 << 4;
    if ((sVar2 != 0) &&
       (((*(ushort *)((uint3)((ushort)PTR_DAT_0924ac & 0x3fff) + 0xf0000) & 0x200) == 0 ||
        ((bVar6 & 0xf) != 0)))) {
      obd_fault_report_deb(0x28,bVar6,DAT_0f1737,DAT_0f178d,1);
      uVar3 = PSW;
    }
    uVar3 = PSW;
    uVar1 = PSW;
    uVar5 = PSW;
    PSW = uVar5 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
    uVar3 = v_mon_state_flags;
    uVar5 = PSW;
    uVar1 = v_mon_state_flags;
    v_mon_state_flags = uVar1 & 0xffef | ((uVar5 & 0x40) >> 6) << 4;
  }
  return;
}


/* ---- disassembly ----
0ccbb6  mov [-r0],r9
0ccbb8  mov [-r0],r6
0ccbba  jnb 0xfd0e.0x5,0x0ccbc6
0ccbbe  jnb 0xfd0e.0x6,0x0ccbc6
0ccbc2  jmpa cc_UC,0x0cccd8
0ccbc6  LAB_0ccbc6: movb RL6,#0x0
0ccbc8  mov r4,0xca80
0ccbcc  jb r4.0x7,0x0ccbf6
0ccbd0  jb 0xfd30.0x8,0x0ccbec
0ccbd4  jnb 0xfdaa.0xe,0x0ccbec
0ccbd8  jb 0xfd5a.0x8,0x0ccbec
0ccbdc  jb 0xfd7a.0x9,0x0ccbec
0ccbe0  jb 0xfd78.0xb,0x0ccbec
0ccbe4  jb 0xfd92.0xe,0x0ccbec
0ccbe8  jnb 0xfd0e.0xa,0x0ccbf6
0ccbec  LAB_0ccbec: mov r4,0x1f00
0ccbf0  mov 0xf6d2,r4
0ccbf4  jmpr cc_UC,0x0ccc62
0ccbf6  LAB_0ccbf6: movb RL6,#0x10
0ccbfa  mov r9,0xf5b6
0ccbfe  sub r9,#0x8000
0ccc02  mov r12,#0x75e4
0ccc06  movbz r13,0xf3fb
0ccc0a  calls 0x09808a
0ccc0e  mov [-r0],r4
0ccc10  cmp r9,#0x0
0ccc12  jmpr cc_SGE,0x0ccc1c
0ccc14  jmpr cc_UC,0x0ccc16
0ccc16  LAB_0ccc16: mov r4,r9
0ccc18  neg r4
0ccc1a  jmpr cc_UC,0x0ccc1e
0ccc1c  LAB_0ccc1c: mov r4,r9
0ccc1e  LAB_0ccc1e: mov r5,[r0+]
0ccc20  cmp r4,r5
0ccc22  jmpr cc_ULE,0x0ccc5a
0ccc24  cmp r9,#0x0
0ccc26  jmpr cc_SGE,0x0ccc38
0ccc28  jnb 0xfd5a.0x5,0x0ccc46
0ccc2c  mov r4,0x1f00
0ccc30  mov 0xf6d2,r4
0ccc34  bclr 0xfd5a.0x5
0ccc36  jmpr cc_UC,0x0ccc46
0ccc38  LAB_0ccc38: jb 0xfd5a.0x5,0x0ccc46
0ccc3c  mov r4,0x1f00
0ccc40  mov 0xf6d2,r4
0ccc44  bset 0xfd5a.0x5
0ccc46  LAB_0ccc46: mov r4,0xf6d2
0ccc4a  cmp r4,#0x0
0ccc4c  jmpr cc_NE,0x0ccc54
0ccc4e  movb RL6,#0x11
0ccc52  jmpr cc_UC,0x0ccc62
0ccc54  LAB_0ccc54: add 0xf6d2,0xff1e
0ccc58  jmpr cc_UC,0x0ccc62
0ccc5a  LAB_0ccc5a: mov r4,0x1f00
0ccc5e  mov 0xf6d2,r4
0ccc62  LAB_0ccc62: movbz r4,RL6
0ccc64  and r4,#0x10
0ccc68  ashr r4,#0x4
0ccc6a  mov r5,0x64ac
0ccc6e  and r4,#0x1
0ccc70  shl r4,#0x4
0ccc72  mov r2,[r5]
0ccc74  and r2,#0xffef
0ccc78  or r2,r4
0ccc7a  shr r4,#0x4
0ccc7c  mov [r5],r2
0ccc7e  cmp r4,#0x0
0ccc80  jmpr cc_EQ,0x0cccc2
0ccc82  jmpr cc_UC,0x0ccc84
0ccc84  LAB_0ccc84: mov r4,0x64ac
0ccc88  mov r5,[r4]
0ccc8a  jnb r5.0x9,0x0ccca0
0ccc8e  jmpr cc_UC,0x0ccc90
0ccc90  LAB_0ccc90: movbz r4,RL6
0ccc92  and r4,#0xf
0ccc96  cmp r4,#0x0
0ccc98  jmpr cc_NE,0x0ccca0
0ccc9a  jmpr cc_UC,0x0ccc9c
0ccc9c  LAB_0ccc9c: movb RL4,#0x0
0ccc9e  jmpr cc_UC,0x0cccbe
0ccca0  LAB_0ccca0: mov r4,#0x1
0ccca2  mov [-r0],r4
0ccca4  mov r12,#0x28
0ccca8  movbz r13,RL6
0cccaa  movbz r14,0x1737
0cccae  movbz r15,0x178d
0cccb2  calls 0x0ae28c
0cccb6  add r0,#0x2
0cccb8  movb RL4,#0x0
0cccba  bmov r4.0x0,0xff10.0x6
0cccbe  LAB_0cccbe: movbs r4,RL4
0cccc0  jmpr cc_UC,0x0cccce
0cccc2  LAB_0cccc2: mov r4,0x64ac
0cccc6  mov r5,[r4]
0cccc8  shr r5,#0x8
0cccca  and r5,#0x1
0ccccc  mov r4,r5
0cccce  LAB_0cccce: cmp r4,#0x0
0cccd0  bmovn 0xff10.0x6,0xff10.0x3
0cccd4  bmov 0xfd5a.0x4,0xff10.0x6
0cccd8  LAB_0cccd8: mov r6,[r0+]
0cccda  mov r9,[r0+]
0cccdc  rets
*/
