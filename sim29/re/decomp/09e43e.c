// alt_com_odrv_diag_cb @ 09e43e  (312 bytes)

/* Smart-driver SPI diagnostic callback for Smart Charge ALT_COM output (bit 13 of 0xF858..0xF860):
   reports DTC 0x70 (P1632) via 0ae28c, updates 0xFDF2.1 & status 0xE029 */

void alt_com_odrv_diag_cb(void)

{
  byte bVar1;
  byte bVar2;
  ushort uVar3;
  undefined2 uVar4;
  byte bVar5;
  ushort uVar6;
  
  uVar3 = DAT_00f860;
  if ((uVar3 & 0x2000) == 0) {
    alt_ubatt_flt_mirror();
    uVar3 = DAT_00fdaa;
    if (((uVar3 & 0x4000) != 0) && (uVar3 = v_alt_ctrl_flags, (uVar3 & 2) == 0)) {
      bVar1 = v_alt_pwm1_duty_u8;
      bVar5 = (byte)((ushort)DAT_0f215e >> 8);
      bVar2 = v_alt_pwm1_duty_u8;
      if (((bVar5 == bVar2 || bVar5 < bVar1) &&
          (bVar1 = v_alt_pwm1_duty_u8, bVar1 <= (byte)((ushort)DAT_0f215c >> 8))) ||
         (uVar3 = DAT_00f85e, (uVar3 & 0x2000) != 0)) {
        uVar6 = 0x10;
        uVar3 = DAT_00f85e;
        if ((uVar3 & 0x2000) != 0) {
          uVar3 = DAT_00f858;
          if ((uVar3 & 0x2000) == 0) {
            uVar3 = DAT_00f85a;
            if ((uVar3 & 0x2000) == 0) {
              uVar3 = DAT_00f85c;
              if ((uVar3 & 0x2000) != 0) {
                uVar6 = 0x14;
                uVar3 = DAT_00f85c;
                DAT_00f85c = uVar3 & 0xdfff;
              }
            }
            else {
              uVar6 = 0x12;
              uVar3 = DAT_00f85a;
              DAT_00f85a = uVar3 & 0xdfff;
            }
          }
          else {
            uVar6 = 0x11;
            uVar3 = DAT_00f858;
            DAT_00f858 = uVar3 & 0xdfff;
          }
        }
        goto LAB_09e4f0;
      }
    }
    uVar6 = 0;
    uVar3 = DAT_00f858;
    DAT_00f858 = uVar3 & 0xdfff;
    uVar3 = DAT_00f85a;
    DAT_00f85a = uVar3 & 0xdfff;
    uVar3 = DAT_00f85c;
    DAT_00f85c = uVar3 & 0xdfff;
  }
  else {
    uVar6 = 0;
  }
LAB_09e4f0:
  *(ushort *)((uint3)((ushort)PTR_DAT_09277c & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)((ushort)PTR_DAT_09277c & 0x3fff) + 0xf0000) & 0xffef | (uVar6 >> 4) << 4;
  if ((uVar6 >> 4 != 0) &&
     (((*(ushort *)((uint3)((ushort)PTR_DAT_09277c & 0x3fff) + 0xf0000) & 0x200) == 0 ||
      ((uVar6 & 0xf) != 0)))) {
    obd_fault_report_deb(0x70,uVar6,DAT_0f174d,DAT_0f17a3,1);
    uVar4 = PSW;
  }
  uVar4 = PSW;
  uVar3 = PSW;
  uVar6 = PSW;
  PSW = uVar6 & 0xffbf | ((uVar3 & 8) >> 3 ^ 1) << 6;
  uVar4 = v_diag_hist_flags;
  uVar6 = PSW;
  uVar3 = v_diag_hist_flags;
  v_diag_hist_flags = uVar3 & 0xfffd | ((uVar6 & 0x40) >> 6) << 1;
  v_alt_com_odrv_st =
       (byte)*(undefined2 *)((uint3)((ushort)PTR_DAT_09277c & 0x3fff) + 0xf0000) & 0xf;
  return;
}


/* ---- disassembly ----
09e43e  mov [-r0],r9
09e440  mov r4,0xf860
09e444  and r4,#0x2000
09e448  cmp r4,#0x0
09e44a  jmpr cc_NE,0x09e4ee
09e44c  calls 0x09dbfc
09e450  jnb 0xfdaa.0xe,0x09e4da
09e454  jb 0xfd1a.0x1,0x09e4da
09e458  mov r4,0x215e
09e45c  shr r4,#0x8
09e45e  cmpb RL4,0xe024
09e462  jmpr cc_UGT,0x09e470
09e464  mov r4,0x215c
09e468  shr r4,#0x8
09e46a  cmpb RL4,0xe024
09e46e  jmpr cc_NC,0x09e47c
09e470  LAB_09e470: mov r4,0xf85e
09e474  and r4,#0x2000
09e478  cmp r4,#0x0
09e47a  jmpr cc_EQ,0x09e4da
09e47c  LAB_09e47c: mov r9,#0x10
09e480  mov r4,0xf85e
09e484  and r4,#0x2000
09e488  cmp r4,#0x0
09e48a  jmpr cc_EQ,0x09e4f0
09e48c  mov r4,0xf858
09e490  and r4,#0x2000
09e494  cmp r4,#0x0
09e496  jmpr cc_EQ,0x09e4a6
09e498  mov r9,#0x11
09e49c  mov r4,#0xdfff
09e4a0  and 0xf858,r4
09e4a4  jmpr cc_UC,0x09e4f0
09e4a6  LAB_09e4a6: mov r4,0xf85a
09e4aa  and r4,#0x2000
09e4ae  cmp r4,#0x0
09e4b0  jmpr cc_EQ,0x09e4c0
09e4b2  mov r9,#0x12
09e4b6  mov r4,#0xdfff
09e4ba  and 0xf85a,r4
09e4be  jmpr cc_UC,0x09e4f0
09e4c0  LAB_09e4c0: mov r4,0xf85c
09e4c4  and r4,#0x2000
09e4c8  cmp r4,#0x0
09e4ca  jmpr cc_EQ,0x09e4f0
09e4cc  mov r9,#0x14
09e4d0  mov r4,#0xdfff
09e4d4  and 0xf85c,r4
09e4d8  jmpr cc_UC,0x09e4f0
09e4da  LAB_09e4da: mov r9,#0x0
09e4dc  mov r4,#0xdfff
09e4e0  and 0xf858,r4
09e4e4  and 0xf85a,r4
09e4e8  and 0xf85c,r4
09e4ec  jmpr cc_UC,0x09e4f0
09e4ee  LAB_09e4ee: mov r9,#0x0
09e4f0  LAB_09e4f0: mov r4,#0x10
09e4f4  and r4,r9
09e4f6  shr r4,#0x4
09e4f8  mov r5,0x677c
09e4fc  and r4,#0x1
09e4fe  shl r4,#0x4
09e500  mov r2,[r5]
09e502  and r2,#0xffef
09e506  or r2,r4
09e508  shr r4,#0x4
09e50a  mov [r5],r2
09e50c  cmp r4,#0x0
09e50e  jmpr cc_EQ,0x09e54e
09e510  jmpr cc_UC,0x09e512
09e512  LAB_09e512: mov r4,0x677c
09e516  mov r5,[r4]
09e518  jnb r5.0x9,0x09e52c
09e51c  jmpr cc_UC,0x09e51e
09e51e  LAB_09e51e: mov r4,#0xf
09e520  and r4,r9
09e522  cmp r4,#0x0
09e524  jmpr cc_NE,0x09e52c
09e526  jmpr cc_UC,0x09e528
09e528  LAB_09e528: movb RL4,#0x0
09e52a  jmpr cc_UC,0x09e54a
09e52c  LAB_09e52c: mov r4,#0x1
09e52e  mov [-r0],r4
09e530  mov r12,#0x70
09e534  mov r13,r9
09e536  movbz r14,0x174d
09e53a  movbz r15,0x17a3
09e53e  calls 0x0ae28c
09e542  add r0,#0x2
09e544  movb RL4,#0x0
09e546  bmov r4.0x0,0xff10.0x6
09e54a  LAB_09e54a: movbs r4,RL4
09e54c  jmpr cc_UC,0x09e55a
09e54e  LAB_09e54e: mov r4,0x677c
09e552  mov r5,[r4]
09e554  shr r5,#0x8
09e556  and r5,#0x1
09e558  mov r4,r5
09e55a  LAB_09e55a: cmp r4,#0x0
09e55c  bmovn 0xff10.0x6,0xff10.0x3
09e560  bmov 0xfdf2.0x1,0xff10.0x6
09e564  mov r4,0x677c
09e568  mov r5,[r4]
09e56a  and r5,#0xf
09e56e  movb 0xe029,RL5
09e572  mov r9,[r0+]
09e574  rets
*/
