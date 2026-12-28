// knk_isr_cc12_window @ 0a1e7e  (180 bytes)

/* Interrupt CC12, start and end of the knock listening window. At the START (pin P2.12 now high,
   0a1ef8) it stores the measured value of the window before, 0xF9A2 x 64, into 0xF95A of the
   previous cylinder and sets the end tooth from 0xCDE7. At the END (pin low, 0a1e86) it steps
   0xCDFB to the next cylinder, sets its start tooth from 0xCDE3, sends the 5 set-up bytes of that
   cylinder to the knock chip (0xCD78) and starts the analog conversion of the value just measured.
   So the chip is set up only between windows, as its data sheet asks. CORRECTS the older text,
   which had start and end swapped */

void knk_isr_cc12_window(void)

{
  ushort uVar1;
  
  if ((P2 & 0x1000) == 0) {
    v_knk_cyl = *(byte *)(v_knk_cyl + 0xb552);
    uVar1 = (ushort)v_knk_cyl;
    __atomic(1);
    CC12 = (ushort)*(byte *)(uVar1 + 0xcde3);
    if (0x78 < CC12) {
      CC12 = CC12 - 0x78;
    }
    v_knk_spi_frame = 0x46;
    DAT_00cd79 = *(undefined1 *)(uVar1 + 0xcdeb);
    DAT_00cd7a = *(undefined1 *)(uVar1 + 0xcdf7);
    DAT_00cd7b = *(undefined1 *)(uVar1 + 0xcdf3);
    DAT_00cd7c = *(undefined1 *)(uVar1 + 0xcdef);
    v_mon_status = v_mon_status & 0x7fff | v_spi_req & 0x8000;
    v_spi_req = v_spi_req | 0x8000;
    T6IC = T6IC & 0xff7f | 0x80;
    v_adc_inj_req = v_adc_inj_req | 0x8000;
    __atomic(3);
    if ((v_sys_flags & 0x4000) == 0) {
      v_sys_flags = v_sys_flags | 0x4000;
      ADEIC = ADEIC | 0x80;
    }
  }
  else {
    *(short *)((ushort)*(byte *)(v_knk_cyl + 0xb550) * 2 + -0x6a6) = v_adc_inj_res << 6;
    __atomic(1);
    CC12 = (ushort)*(byte *)(v_knk_cyl + 0xcde7);
    if (0x78 < CC12) {
      CC12 = CC12 - 0x78;
    }
  }
  CCM3 = (CCM3 | 0xf) & 0xfffa | 0xf;
  return;
}


/* ---- disassembly ----
0a1e7e  scxt 0xfe10,#0xf33a
0a1e82  jb 0xffc0.0xc,0x0a1ef8
0a1e86  movbz r0,0xcdfb
0a1e8a  movb RL0,[r0+#0xb552]
0a1e8e  movb 0xcdfb,RL0
0a1e92  atomic #0x1
0a1e94  bfldl 0xff58,#0x0,#0xf
0a1e98  movb RL1,[r0+#0xcde3]
0a1e9c  movb RH1,#0x0
0a1e9e  cmp r1,#0x78
0a1ea2  jmpr cc_ULE,0x0a1ea8
0a1ea4  sub r1,#0x78
0a1ea8  LAB_0a1ea8: mov 0xfe98,r1
0a1eac  bfldl 0xff58,#0x5,#0xf
0a1eb0  movb RL1,#0x46
0a1eb4  movb 0xcd78,RL1
0a1eb8  movb RL1,[r0+#0xcdeb]
0a1ebc  movb 0xcd79,RL1
0a1ec0  movb RL1,[r0+#0xcdf7]
0a1ec4  movb 0xcd7a,RL1
0a1ec8  movb RL1,[r0+#0xcdf3]
0a1ecc  movb 0xcd7b,RL1
0a1ed0  movb RL1,[r0+#0xcdef]
0a1ed4  movb 0xcd7c,RL1
0a1ed8  bmov 0xfd94.0xf,0xfdea.0xf
0a1edc  bset 0xfdea.0xf
0a1ede  extr #0x1
0a1ee0  bfldl 0xff68,#0x80,#0x80
0a1ee4  mov r0,#0x8000
0a1ee8  or 0xf9cc,r0
0a1eec  atomic #0x3
0a1eee  jb 0xfd96.0xe,0x0a1ef6
0a1ef2  bset 0xfd96.0xe
0a1ef4  bset 0xff9a.0x7
0a1ef6  LAB_0a1ef6: jmpr cc_UC,0x0a1f2e
0a1ef8  LAB_0a1ef8: mov r1,0xf9a2
0a1efc  movbz r0,0xcdfb
0a1f00  movb RL0,[r0+#0xb550]
0a1f04  shl r0,#0x1
0a1f06  shl r1,#0x6
0a1f08  mov [r0+#0xf95a],r1
0a1f0c  movbz r0,0xcdfb
0a1f10  atomic #0x1
0a1f12  bfldl 0xff58,#0x0,#0xf
0a1f16  movb RL1,[r0+#0xcde7]
0a1f1a  movb RH1,#0x0
0a1f1c  cmp r1,#0x78
0a1f20  jmpr cc_ULE,0x0a1f26
0a1f22  sub r1,#0x78
0a1f26  LAB_0a1f26: mov 0xfe98,r1
0a1f2a  bfldl 0xff58,#0x5,#0xf
0a1f2e  LAB_0a1f2e: pop 0xfe10
0a1f30  reti
*/
