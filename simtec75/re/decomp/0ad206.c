// diag_service_dispatch @ 0ad206  (114 bytes)

/* look up SID 0xF436 in table 0x919DA (26 x {far fn, sid, flag, mask_phys, mask_func}); functional
   (0xFD02.4) only flag 0xAA ($1A,$A9); NRC 0x11/0x33 in 0xF435 */

void diag_service_dispatch(void)

{
  short sVar1;
  ushort uVar2;
  
  sVar1 = 0x19da;
  v_diag_nrc = '\x11';
  uVar2 = 0;
  if (uRam091aaa != 0) {
    do {
      if (*(char *)((uint3)(sVar1 + 4) + 0x90000) == v_diag_sid) {
        diag_service_mask_check(sVar1 + 6);
        if (v_diag_nrc != '\0') {
          return;
        }
        if ((((DAT_00fd02 & 0x10) == 0) || (*(char *)((uint3)(sVar1 + 5) + 0x90000) != -0x56)) &&
           ((DAT_00fd02 & 0x10) != 0)) {
          v_diag_nrc = 0x11;
          return;
        }
        sys_call_far_r4r5();
        return;
      }
      sVar1 = sVar1 + 8;
      uVar2 = uVar2 + 1;
    } while (uVar2 < uRam091aaa);
  }
  return;
}


/* ---- disassembly ----
0ad206  mov r12,#0x19da
0ad20a  mov r13,#0x24
0ad20e  movb RL1,#0x11
0ad212  movb 0xf435,RL1
0ad216  mov r14,#0x0
0ad218  mov r15,#0x0
0ad21a  cmp r15,0x9aaa
0ad21e  jmpr cc_NC,0x0ad276
0ad220  LAB_0ad220: extp r13, #0x1
0ad222  movb RL1,[r12+#0x4]
0ad226  cmpb RL1,0xf436
0ad22a  jmpr cc_NE,0x0ad26a
0ad22c  mov [-r0],r12
0ad22e  mov [-r0],r13
0ad230  add r12,#0x6
0ad232  calls 0x0ad278
0ad236  mov r13,[r0+]
0ad238  mov r12,[r0+]
0ad23a  movb RL1,0xf435
0ad23e  jmpr cc_NE,0x0ad276
0ad240  jnb 0xfd02.0x4,0x0ad250
0ad244  extp r13, #0x1
0ad246  movb RL2,[r12+#0x5]
0ad24a  cmpb RL2,#0xaa
0ad24e  jmpr cc_EQ,0x0ad254
0ad250  LAB_0ad250: jb 0xfd02.0x4,0x0ad260
0ad254  LAB_0ad254: extp r13, #0x2
0ad256  mov r4,[r12+]
0ad258  mov r5,[r12]
0ad25a  calls 0x0bfff8
0ad25e  rets
0ad260  LAB_0ad260: movb RL1,#0x11
0ad264  movb 0xf435,RL1
0ad268  rets
0ad26a  LAB_0ad26a: add r12,#0x8
0ad26e  add r14,#0x1
0ad270  cmp r14,0x9aaa
0ad274  jmpr cc_C,0x0ad220
0ad276  LAB_0ad276: rets
*/
