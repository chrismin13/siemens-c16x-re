// sens_pedal_latch_verify @ 0d0912  (164 bytes)

/* Called by nvm_warmram_verify_all (0cdb20): verifies triple-redundant integrity of APP fault bits
   0xFDFE.7..9 against 0xE7BE..C3 (b0-1==bit, b1==b0+1, b1-2==bit) */

void sens_pedal_latch_verify(void)

{
  byte bVar1;
  byte bVar2;
  ushort uVar3;
  
  bVar1 = v_app1_flt_mirror;
  uVar3 = v_imm_sec_flags;
  if (bVar1 - 1 == (uVar3 & 0x80) >> 7) {
    bVar1 = v_app1_flt_mirror;
    bVar2 = DAT_00e7bf;
    if (bVar1 + 1 == (ushort)bVar2) {
      bVar1 = DAT_00e7bf;
      uVar3 = v_imm_sec_flags;
      if (bVar1 - 2 == (uVar3 & 0x80) >> 7) {
        bVar1 = v_app2_flt_mirror;
        uVar3 = v_imm_sec_flags;
        if (bVar1 - 1 == (uVar3 & 0x100) >> 8) {
          bVar1 = v_app2_flt_mirror;
          bVar2 = DAT_00e7c1;
          if (bVar1 + 1 == (ushort)bVar2) {
            bVar1 = DAT_00e7c1;
            uVar3 = v_imm_sec_flags;
            if (bVar1 - 2 == (uVar3 & 0x100) >> 8) {
              bVar1 = v_app_corr_flt_mirror;
              uVar3 = v_imm_sec_flags;
              if (bVar1 - 1 == (uVar3 & 0x200) >> 9) {
                bVar1 = v_app_corr_flt_mirror;
                bVar2 = DAT_00e7c3;
                if (bVar1 + 1 == (ushort)bVar2) {
                  bVar1 = DAT_00e7c3;
                  uVar3 = v_imm_sec_flags;
                  if (bVar1 - 2 == (uVar3 & 0x200) >> 9) {
                    uVar3 = PSW;
                    PSW = uVar3 & 0xffbf;
                    return;
                  }
                }
              }
            }
          }
        }
      }
    }
  }
  uVar3 = PSW;
  PSW = uVar3 | 0x40;
  return;
}


/* ---- disassembly ----
0d0912  movbz r4,0xe7be
0d0916  sub r4,#0x1
0d0918  mov r5,#0x0
0d091a  bmov r5.0x0,0xfdfe.0x7
0d091e  cmp r4,r5
0d0920  jmpr cc_NE,0x0d09ae
0d0922  jmpr cc_UC,0x0d0924
0d0924  LAB_0d0924: movbz r4,0xe7be
0d0928  add r4,#0x1
0d092a  movbz r5,0xe7bf
0d092e  cmp r4,r5
0d0930  jmpr cc_NE,0x0d09ae
0d0932  jmpr cc_UC,0x0d0934
0d0934  LAB_0d0934: movbz r4,0xe7bf
0d0938  sub r4,#0x2
0d093a  mov r5,#0x0
0d093c  bmov r5.0x0,0xfdfe.0x7
0d0940  cmp r4,r5
0d0942  jmpr cc_NE,0x0d09ae
0d0944  jmpr cc_UC,0x0d0946
0d0946  LAB_0d0946: movbz r4,0xe7c0
0d094a  sub r4,#0x1
0d094c  mov r5,#0x0
0d094e  bmov r5.0x0,0xfdfe.0x8
0d0952  cmp r4,r5
0d0954  jmpr cc_NE,0x0d09ae
0d0956  jmpr cc_UC,0x0d0958
0d0958  LAB_0d0958: movbz r4,0xe7c0
0d095c  add r4,#0x1
0d095e  movbz r5,0xe7c1
0d0962  cmp r4,r5
0d0964  jmpr cc_NE,0x0d09ae
0d0966  jmpr cc_UC,0x0d0968
0d0968  LAB_0d0968: movbz r4,0xe7c1
0d096c  sub r4,#0x2
0d096e  mov r5,#0x0
0d0970  bmov r5.0x0,0xfdfe.0x8
0d0974  cmp r4,r5
0d0976  jmpr cc_NE,0x0d09ae
0d0978  jmpr cc_UC,0x0d097a
0d097a  LAB_0d097a: movbz r4,0xe7c2
0d097e  sub r4,#0x1
0d0980  mov r5,#0x0
0d0982  bmov r5.0x0,0xfdfe.0x9
0d0986  cmp r4,r5
0d0988  jmpr cc_NE,0x0d09ae
0d098a  jmpr cc_UC,0x0d098c
0d098c  LAB_0d098c: movbz r4,0xe7c2
0d0990  add r4,#0x1
0d0992  movbz r5,0xe7c3
0d0996  cmp r4,r5
0d0998  jmpr cc_NE,0x0d09ae
0d099a  jmpr cc_UC,0x0d099c
0d099c  LAB_0d099c: movbz r4,0xe7c3
0d09a0  sub r4,#0x2
0d09a2  mov r5,#0x0
0d09a4  bmov r5.0x0,0xfdfe.0x9
0d09a8  cmp r4,r5
0d09aa  jmpr cc_NE,0x0d09ae
0d09ac  jmpr cc_UC,0x0d09b2
0d09ae  LAB_0d09ae: bset 0xff10.0x6
0d09b0  jmpr cc_UC,0x0d09b4
0d09b2  LAB_0d09b2: bclr 0xff10.0x6
0d09b4  LAB_0d09b4: rets
*/
