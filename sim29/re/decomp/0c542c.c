// lam_pi_steady_check @ 0c542c  (66 bytes)

/* Checks lambda PI mean stability |PI - prev| < 0xF1B18 -> sets 0xFDAE.5 (called on PI switch in
   0c31be) */

void lam_pi_steady_check(void)

{
  short sVar1;
  ushort uVar2;
  
  sVar1 = v_lam_bank_ptr;
  uVar2 = v_lam_cl_flags;
  if ((uVar2 & 1) == 0) {
    *(undefined2 *)((uint3)(sVar1 + 0x44U & 0x3fff) + 0xf0000) =
         *(undefined2 *)((uint3)(sVar1 + 8U & 0x3fff) + 0xf0000);
  }
  else {
    uVar2 = lib_absdiff_s16(*(undefined2 *)((uint3)(sVar1 + 8U & 0x3fff) + 0xf0000),
                            *(undefined2 *)((uint3)(sVar1 + 0x44U & 0x3fff) + 0xf0000));
    if (uVar2 < DAT_0f1b18) {
      uVar2 = v_lam_cl_flags;
      v_lam_cl_flags = uVar2 | 0x20;
    }
    else {
      uVar2 = v_lam_cl_flags;
      v_lam_cl_flags = uVar2 & 0xffdf;
      *(undefined2 *)((uint3)(sVar1 + 0x44U & 0x3fff) + 0xf0000) =
           *(undefined2 *)((uint3)(sVar1 + 8U & 0x3fff) + 0xf0000);
    }
  }
  return;
}


/* ---- disassembly ----
0c542c  mov [-r0],r9
0c542e  mov [-r0],r7
0c5430  mov [-r0],r6
0c5432  mov r9,0xd008
0c5436  jnb 0xfdae.0x0,0x0c545e
0c543a  mov r6,r9
0c543c  add r6,#0x8
0c5440  mov r12,[r6]
0c5442  mov r7,r9
0c5444  add r7,#0x44
0c5448  mov r13,[r7]
0c544a  calls 0x09905a
0c544e  cmp r4,0x1b18
0c5452  jmpr cc_NC,0x0c5458
0c5454  bset 0xfdae.0x5
0c5456  jmpr cc_UC,0x0c5466
0c5458  LAB_0c5458: bclr 0xfdae.0x5
0c545a  mov [r7],[r6]
0c545c  jmpr cc_UC,0x0c5466
0c545e  LAB_0c545e: mov r4,[r9+#0x8]
0c5462  mov [r9+#0x44],r4
0c5466  LAB_0c5466: mov r6,[r0+]
0c5468  mov r7,[r0+]
0c546a  mov r9,[r0+]
0c546c  rets
*/
