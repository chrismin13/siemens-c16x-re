// obd_immo_diag @ 0db5be  (306 bytes)

/* Task 0x54, every 200 ms (pointer 93048): immobiliser codes. P1610 symptom 2 = immobiliser not set
   up (FD34.10 off), 1 = its stored data is bad (0xCCF2 bits 0, 1); P1611 = wrong security code sent
   by a tester (FD36.0). Once the start check has ended (FD34.13) with ignition on: P1613 = no
   status answer (0xCC9B and 0xCC9C both 0), P1614 symptom 3 = answer all zero (FD34.14), 1 = wrong
   answer (0xCC9E bit 6), P1615 and P1616 = answer all zero with 0xCC9B bit 7 or its low four bits
   set. It only reports, it does not block the engine. P1612 (0x4B) is reported nowhere */

void obd_immo_diag(void)

{
  undefined1 uVar1;
  undefined2 uVar2;
  
  if ((DAT_00fd34 & 0x400) == 0) {
    uVar1 = 2;
  }
  else {
    if ((DAT_00ccf2 & 3) == 0) {
      obd_fault_report_deb(0x49,0);
      goto LAB_0db5ee;
    }
    uVar1 = 1;
  }
  DAT_00fd34 = DAT_00fd34 & 0xdfff;
  obd_fault_report_deb(0x49,uVar1);
LAB_0db5ee:
  DAT_00fda6 = DAT_00fda6 & 0xfdff | ((v_flt_status_tmp & 2) >> 1) << 9;
  obd_fault_report_deb(0x4a,(v_can_flags & 1) != 0);
  DAT_00fda6 = DAT_00fda6 & 0xfbff | ((v_flt_status_tmp & 2) >> 1) << 10;
  if (((v_pwr_flags & 0x800) != 0) && ((DAT_00fd34 & 0x2000) != 0)) {
    if ((DAT_00cc9c == '\0') && (DAT_00cc9b == 0)) {
      uVar1 = 1;
    }
    else {
      uVar1 = 0;
    }
    obd_fault_report_deb(0x4c,uVar1);
    DAT_00fda6 = DAT_00fda6 & 0xefff | ((v_flt_status_tmp & 2) >> 1) << 0xc;
    if ((DAT_00cc9c == '\0') && (DAT_00cc9b == 0)) {
      obd_fault_report_deb(0x4d,0);
      DAT_00fda6 = DAT_00fda6 & 0xdfff | ((v_flt_status_tmp & 2) >> 1) << 0xd;
      obd_fault_report_deb(0x4e,0);
      DAT_00fda6 = DAT_00fda6 & 0xbfff | ((v_flt_status_tmp & 2) >> 1) << 0xe;
      obd_fault_report_deb(0x4f,0);
    }
    else {
      DAT_00fd82 = DAT_00fd82 & 0xfeff;
      if ((DAT_00fd34 & 0x4000) == 0) {
        if ((DAT_00cc9e & 0x40) == 0) {
          uVar2 = 0;
        }
        else {
          uVar2 = 1;
        }
      }
      else {
        uVar2 = 3;
        DAT_00fd82 = DAT_00fd82 | 0x100;
      }
      obd_fault_report_deb(0x4d,uVar2);
      DAT_00fda6 = DAT_00fda6 & 0xdfff | ((v_flt_status_tmp & 2) >> 1) << 0xd;
      if (((DAT_00cc9b & 0x80) == 0) || ((DAT_00fd82 & 0x100) == 0)) {
        uVar1 = 0;
      }
      else {
        uVar1 = 1;
      }
      obd_fault_report_deb(0x4e,uVar1);
      DAT_00fda6 = DAT_00fda6 & 0xbfff | ((v_flt_status_tmp & 2) >> 1) << 0xe;
      if (((DAT_00fd82 & 0x100) == 0) || ((DAT_00cc9b & 0xf) == 0)) {
        uVar2 = 0;
      }
      else {
        uVar2 = 1;
      }
      obd_fault_report_deb(0x4f,uVar2);
    }
    DAT_00fda6 = DAT_00fda6 & 0x7fff | ((v_flt_status_tmp & 2) >> 1) << 0xf;
  }
  return;
}


/* ---- disassembly ----
0db5be  jb 0xfd34.0xa,0x0db5c8
0db5c2  bclr 0xfd34.0xd
0db5c4  movb RL1,#0x2
0db5c6  jmpr cc_UC,0x0db5d4
0db5c8  LAB_0db5c8: mov r12,0xccf2
0db5cc  and r12,#0x3
0db5ce  jmpr cc_EQ,0x0db5e4
0db5d0  bclr 0xfd34.0xd
0db5d2  movb RL1,#0x1
0db5d4  LAB_0db5d4: mov [-r0],r1
0db5d6  mov r12,#0x49
0db5da  mov r1,[r0+]
0db5dc  movbz r13,RL1
0db5de  calls 0x0b6b68
0db5e2  jmpr cc_UC,0x0db5ee
0db5e4  LAB_0db5e4: mov r12,#0x49
0db5e8  mov r13,#0x0
0db5ea  calls 0x0b6b68
0db5ee  LAB_0db5ee: bmov 0xfda6.0x9,0xfd9c.0x1
0db5f2  jnb 0xfd36.0x0,0x0db5fa
0db5f6  movb RL1,#0x1
0db5f8  jmpr cc_UC,0x0db5fc
0db5fa  LAB_0db5fa: movb RL1,#0x0
0db5fc  LAB_0db5fc: mov [-r0],r1
0db5fe  mov r12,#0x4a
0db602  mov r1,[r0+]
0db604  movbz r13,RL1
0db606  calls 0x0b6b68
0db60a  bmov 0xfda6.0xa,0xfd9c.0x1
0db60e  jb 0xfd8a.0xb,0x0db616
0db612  jmpa cc_UC,0x0db6ee
0db616  LAB_0db616: jb 0xfd34.0xd,0x0db61e
0db61a  jmpa cc_UC,0x0db6ee
0db61e  LAB_0db61e: movb RL1,0xcc9c
0db622  jmpr cc_NE,0x0db62e
0db624  movb RL2,0xcc9b
0db628  jmpr cc_NE,0x0db62e
0db62a  movb RL1,#0x1
0db62c  jmpr cc_UC,0x0db630
0db62e  LAB_0db62e: movb RL1,#0x0
0db630  LAB_0db630: mov [-r0],r1
0db632  mov r12,#0x4c
0db636  mov r1,[r0+]
0db638  movbz r13,RL1
0db63a  calls 0x0b6b68
0db63e  bmov 0xfda6.0xc,0xfd9c.0x1
0db642  movb RL1,0xcc9c
0db646  jmpr cc_NE,0x0db650
0db648  movb RL2,0xcc9b
0db64c  jmpa cc_EQ,0x0db6c4
0db650  LAB_0db650: bclr 0xfd82.0x8
0db652  jnb 0xfd34.0xe,0x0db65c
0db656  movb RL1,#0x3
0db658  bset 0xfd82.0x8
0db65a  jmpr cc_UC,0x0db66a
0db65c  LAB_0db65c: movb RL1,0xcc9e
0db660  jnb r1.0x6,0x0db668
0db664  movb RL1,#0x1
0db666  jmpr cc_UC,0x0db66a
0db668  LAB_0db668: movb RL1,#0x0
0db66a  LAB_0db66a: mov [-r0],r1
0db66c  mov r12,#0x4d
0db670  mov r1,[r0+]
0db672  movbz r13,RL1
0db674  calls 0x0b6b68
0db678  bmov 0xfda6.0xd,0xfd9c.0x1
0db67c  movb RL1,0xcc9b
0db680  jnb r1.0x7,0x0db68c
0db684  jnb 0xfd82.0x8,0x0db68c
0db688  movb RL1,#0x1
0db68a  jmpr cc_UC,0x0db68e
0db68c  LAB_0db68c: movb RL1,#0x0
0db68e  LAB_0db68e: mov [-r0],r1
0db690  mov r12,#0x4e
0db694  mov r1,[r0+]
0db696  movbz r13,RL1
0db698  calls 0x0b6b68
0db69c  bmov 0xfda6.0xe,0xfd9c.0x1
0db6a0  jnb 0xfd82.0x8,0x0db6b2
0db6a4  movb RL1,0xcc9b
0db6a8  andb RL1,#0xf
0db6ac  jmpr cc_EQ,0x0db6b2
0db6ae  movb RL1,#0x1
0db6b0  jmpr cc_UC,0x0db6b4
0db6b2  LAB_0db6b2: movb RL1,#0x0
0db6b4  LAB_0db6b4: mov [-r0],r1
0db6b6  mov r12,#0x4f
0db6ba  mov r1,[r0+]
0db6bc  movbz r13,RL1
0db6be  calls 0x0b6b68
0db6c2  jmpr cc_UC,0x0db6ea
0db6c4  LAB_0db6c4: mov r12,#0x4d
0db6c8  mov r13,#0x0
0db6ca  calls 0x0b6b68
0db6ce  bmov 0xfda6.0xd,0xfd9c.0x1
0db6d2  mov r12,#0x4e
0db6d6  mov r13,#0x0
0db6d8  calls 0x0b6b68
0db6dc  bmov 0xfda6.0xe,0xfd9c.0x1
0db6e0  mov r12,#0x4f
0db6e4  mov r13,#0x0
0db6e6  calls 0x0b6b68
0db6ea  LAB_0db6ea: bmov 0xfda6.0xf,0xfd9c.0x1
0db6ee  LAB_0db6ee: rets
*/
