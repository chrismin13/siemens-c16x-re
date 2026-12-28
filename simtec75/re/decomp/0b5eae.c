// obd_monitor_inhibit @ 0b5eae  (556 bytes)

/* recomputes fault-dependent monitor inhibit bits 0xFD44.0-6/.10/.11 and 0xFD42.15 on 0xFD44.7 */

void obd_monitor_inhibit(void)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  short unaff_r8;
  
  if ((v_obd_mon_inhibit & 0x80) != 0) {
    if ((((((((DAT_00fda4 & 4) == 0) && ((v_misf_map_flags & 0x20) == 0)) &&
           ((v_misf_map_flags & 0x40) == 0)) &&
          (((v_air_flags & 0x10) == 0 && ((v_air_sens_flags & 0x400) == 0)))) &&
         ((v_tps_start_flags & 0x100) == 0)) &&
        (((v_flt_present_bits & 2) == 0 && ((v_cru_flags & 2) == 0)))) &&
       ((v_flt_present_bits & 0x80) == 0)) {
      PSW = PSW & 0xffbf;
    }
    else {
      PSW = PSW | 0x40;
    }
    uVar1 = PSW & 0x40;
    if (((((unaff_r8 < 0) || ((DAT_00fdaa & 0x4000) != 0)) || ((DAT_00fdac & 2) != 0)) ||
        ((((DAT_00fdaa & 0x200) != 0 || ((DAT_00fdaa & 0x8000) != 0)) ||
         (((DAT_00fdac & 0x20) != 0 || (((DAT_00fdaa & 0x1000) != 0 || ((DAT_00fdaa & 0x800) != 0)))
          ))))) || ((DAT_00fdac & 0x10) != 0)) {
      v_drv_flags2 = v_drv_flags2 | 0x8000;
    }
    else {
      v_drv_flags2 = v_drv_flags2 & 0x7fff;
    }
    if (((((DAT_00fda4 & 4) == 0) && ((v_flt_present_bits & 0x80) == 0)) &&
        ((v_flt_present_bits & 0x40) == 0)) &&
       ((((v_misf_map_flags & 0x40) == 0 && ((v_air_flags & 0x10) == 0)) &&
        ((v_air_sens_flags & 0x400) == 0)))) {
      PSW = PSW & 0xffbf;
    }
    else {
      PSW = PSW | 0x40;
    }
    uVar2 = PSW & 0x40;
    if (((uVar1 == 0) && ((DAT_00fdaa & 0x200) == 0)) &&
       (((DAT_00fdaa & 0x4000) == 0 && (((DAT_00fdac & 2) == 0 && ((DAT_00fdac & 0x10) == 0)))))) {
      PSW = PSW & 0xffbf;
    }
    else {
      PSW = PSW | 0x40;
    }
    uVar1 = PSW & 0x40;
    uVar3 = PSW & 2;
    if (((((((DAT_00fda0 & 0x400) == 0) && ((DAT_00fda0 & 0x800) == 0)) &&
          ((DAT_00fda0 & 0x1000) == 0)) &&
         (((DAT_00fda0 & 0x2000) == 0 && ((DAT_00fda0 & 0x4000) == 0)))) &&
        (((DAT_00fda0 & 0x8000) == 0 && (((DAT_00fda2 & 1) == 0 && ((DAT_00fda2 & 2) == 0)))))) &&
       (((((v_flt_present_bits & 0x10) == 0 && ((v_air_sens_flags & 0x400) == 0)) ||
         ((v_tps_start_flags & 0x100) == 0)) && ((v_misf_map_flags & 0x20) == 0)))) {
      PSW = PSW & 0xffbf;
    }
    else {
      PSW = PSW | 0x40;
    }
    uVar4 = PSW & 0x40;
    if (((uVar2 == 0) && ((DAT_00fdaa & 0x200) == 0)) && ((DAT_00fdac & 0x10) == 0)) {
      PSW = PSW & 0xffbf;
    }
    else {
      PSW = PSW | 0x40;
    }
    v_obd_mon_inhibit =
         v_obd_mon_inhibit & 0xf3ef | (uVar1 >> 6) << 10 | (uVar3 >> 1) << 0xb |
         ((PSW & 0x40) >> 6) << 4;
    sys_stub_0d4dea();
    if ((((v_flt_present_bits & 4) == 0) && ((v_flt_present_bits & 2) == 0)) &&
       ((((v_flt_present_bits & 0x80) == 0 &&
         (((v_tps_start_flags & 0x100) == 0 && ((v_flt_present_bits & 0x10) == 0)))) &&
        (((v_flt_present_bits & 0x20) == 0 &&
         (((v_misf_map_flags & 0x20) == 0 && ((v_misf_map_flags & 0x40) == 0)))))))) {
      PSW = PSW & 0xffbf;
    }
    else {
      PSW = PSW | 0x40;
    }
    uVar1 = PSW & 0x40;
    if ((((uVar4 == 0) && ((DAT_00fdaa & 0x200) == 0)) && ((DAT_00fdaa & 0x4000) == 0)) &&
       ((((DAT_00fdac & 0x20) == 0 && ((DAT_00fdaa & 0x400) == 0)) &&
        (((DAT_00e326 & 0x10) == 0 && ((DAT_00e324 & 0x10) == 0)))))) {
      if (((DAT_00fdaa & 0x8000) == 0) && ((DAT_00fdac & 2) == 0)) {
        v_obd_mon_inhibit = v_obd_mon_inhibit | 3;
      }
      else {
        v_obd_mon_inhibit = v_obd_mon_inhibit & 0xfffe | 2;
      }
    }
    else {
      v_obd_mon_inhibit = v_obd_mon_inhibit & 0xfffc;
    }
    if ((((((v_flt_present_bits & 0x80) == 0) && ((v_flt_present_bits & 0x40) == 0)) &&
         ((v_tps_start_flags & 0x100) == 0)) &&
        (((v_air_flags & 0x10) == 0 && ((v_air_sens_flags & 0x400) == 0)))) &&
       ((((v_cru_flags & 2) == 0 && (((DAT_00fda4 & 4) == 0 && ((v_misf_map_flags & 0x20) == 0))))
        && ((v_misf_map_flags & 0x40) == 0)))) {
      PSW = PSW & 0xffbf;
    }
    else {
      PSW = PSW | 0x40;
    }
    uVar2 = PSW & 0x40;
    if ((uVar1 == 0) && ((DAT_00fdaa & 0x200) == 0)) {
      v_obd_mon_inhibit = v_obd_mon_inhibit | 4;
    }
    else {
      v_obd_mon_inhibit = v_obd_mon_inhibit & 0xfffb;
    }
    if (((DAT_00fda4 & 4) == 0) && (c_obd_inhibit_iat_min <= v_iat)) {
      PSW = PSW & 0xffbf;
    }
    else {
      PSW = PSW | 0x40;
    }
    uVar1 = PSW & 0x40;
    if ((uVar2 == 0) && ((DAT_00fdac & 0x10) == 0)) {
      v_obd_mon_inhibit = v_obd_mon_inhibit & 0xffd7;
    }
    else {
      v_obd_mon_inhibit = v_obd_mon_inhibit & 0xfff7 | 0x20;
    }
    if (((((v_flt_present_bits & 0x40) == 0) && ((v_flt_present_bits & 0x80) == 0)) &&
        ((v_air_flags & 0x10) == 0)) &&
       ((((((v_air_sens_flags & 0x400) == 0 && ((v_tps_start_flags & 0x100) == 0)) &&
          (((DAT_00fda4 & 0x8000) == 0 && (((DAT_00fda6 & 2) == 0 && ((DAT_00fda6 & 1) == 0)))))) &&
         ((DAT_00fda0 & 0x4000) == 0)) &&
        ((((((DAT_00fda0 & 0x8000) == 0 && ((DAT_00fda2 & 1) == 0)) && ((DAT_00fda2 & 2) == 0)) &&
          (((DAT_00fda0 & 0x400) == 0 && ((DAT_00fda0 & 0x800) == 0)))) &&
         (((DAT_00fda0 & 0x1000) == 0 && ((DAT_00fda0 & 0x2000) == 0)))))))) {
      PSW = PSW & 0xffbf;
    }
    else {
      PSW = PSW | 0x40;
    }
    if ((uVar1 == 0) && ((DAT_00fdaa & 0x200) == 0)) {
      v_obd_mon_inhibit = v_obd_mon_inhibit & 0xffbf;
    }
    else {
      v_obd_mon_inhibit = v_obd_mon_inhibit | 0x40;
    }
    v_obd_mon_inhibit = v_obd_mon_inhibit & 0xff7f;
  }
  return;
}


/* ---- disassembly ----
0b5eae  mov [-r0],r8
0b5eb0  jb 0xfd44.0x7,0x0b5eb8
0b5eb4  jmpa cc_UC,0x0b60d6
0b5eb8  LAB_0b5eb8: jb 0xfda4.0x2,0x0b5ede
0b5ebc  jb 0xfd58.0x5,0x0b5ede
0b5ec0  jb 0xfd58.0x6,0x0b5ede
0b5ec4  jb 0xfd54.0x4,0x0b5ede
0b5ec8  jb 0xfd56.0xa,0x0b5ede
0b5ecc  jb 0xfd6a.0x8,0x0b5ede
0b5ed0  jb 0xfd9e.0x1,0x0b5ede
0b5ed4  jb 0xfd3c.0x1,0x0b5ede
0b5ed8  jb 0xfd9e.0x7,0x0b5ede
0b5edc  jmpr cc_UC,0x0b5ee2
0b5ede  LAB_0b5ede: bset 0xff10.0x6
0b5ee0  jmpr cc_UC,0x0b5ee4
0b5ee2  LAB_0b5ee2: bclr 0xff10.0x6
0b5ee4  LAB_0b5ee4: bmov r8.0xf,0xff10.0x6
0b5ee8  jmpr cc_N,0x0b5f0a
0b5eea  jb 0xfdaa.0xe,0x0b5f0a
0b5eee  jb 0xfdac.0x1,0x0b5f0a
0b5ef2  jb 0xfdaa.0x9,0x0b5f0a
0b5ef6  jb 0xfdaa.0xf,0x0b5f0a
0b5efa  jb 0xfdac.0x5,0x0b5f0a
0b5efe  jb 0xfdaa.0xc,0x0b5f0a
0b5f02  jb 0xfdaa.0xb,0x0b5f0a
0b5f06  jnb 0xfdac.0x4,0x0b5f0e
0b5f0a  LAB_0b5f0a: bset 0xfd42.0xf
0b5f0c  jmpr cc_UC,0x0b5f10
0b5f0e  LAB_0b5f0e: bclr 0xfd42.0xf
0b5f10  LAB_0b5f10: jb 0xfda4.0x2,0x0b5f2a
0b5f14  jb 0xfd9e.0x7,0x0b5f2a
0b5f18  jb 0xfd9e.0x6,0x0b5f2a
0b5f1c  jb 0xfd58.0x6,0x0b5f2a
0b5f20  jb 0xfd54.0x4,0x0b5f2a
0b5f24  jb 0xfd56.0xa,0x0b5f2a
0b5f28  jmpr cc_UC,0x0b5f2e
0b5f2a  LAB_0b5f2a: bset 0xff10.0x6
0b5f2c  jmpr cc_UC,0x0b5f30
0b5f2e  LAB_0b5f2e: bclr 0xff10.0x6
0b5f30  LAB_0b5f30: bmov r8.0xf,0xff10.0x6
0b5f34  jmpr cc_N,0x0b5f48
0b5f36  jb 0xfdaa.0x9,0x0b5f48
0b5f3a  jb 0xfdaa.0xe,0x0b5f48
0b5f3e  jb 0xfdac.0x1,0x0b5f48
0b5f42  jb 0xfdac.0x4,0x0b5f48
0b5f46  jmpr cc_UC,0x0b5f4c
0b5f48  LAB_0b5f48: bset 0xff10.0x6
0b5f4a  jmpr cc_UC,0x0b5f4e
0b5f4c  LAB_0b5f4c: bclr 0xff10.0x6
0b5f4e  LAB_0b5f4e: bmov 0xfd44.0xa,0xff10.0x6
0b5f52  bcmp 0xfd9e.0x4,0xfd9e.0x5
0b5f56  bcmp 0xff10.0x2,0xfd6a.0x8
0b5f5a  bmov 0xfd44.0xb,0xff10.0x1
0b5f5e  jb 0xfda0.0xa,0x0b5f92
0b5f62  jb 0xfda0.0xb,0x0b5f92
0b5f66  jb 0xfda0.0xc,0x0b5f92
0b5f6a  jb 0xfda0.0xd,0x0b5f92
0b5f6e  jb 0xfda0.0xe,0x0b5f92
0b5f72  jb 0xfda0.0xf,0x0b5f92
0b5f76  jb 0xfda2.0x0,0x0b5f92
0b5f7a  jb 0xfda2.0x1,0x0b5f92
0b5f7e  jb 0xfd9e.0x4,0x0b5f88
0b5f82  jb 0xfd56.0xa,0x0b5f88
0b5f86  jmpr cc_UC,0x0b5f8c
0b5f88  LAB_0b5f88: jb 0xfd6a.0x8,0x0b5f92
0b5f8c  LAB_0b5f8c: jb 0xfd58.0x5,0x0b5f92
0b5f90  jmpr cc_UC,0x0b5f96
0b5f92  LAB_0b5f92: bset 0xff10.0x6
0b5f94  jmpr cc_UC,0x0b5f98
0b5f96  LAB_0b5f96: bclr 0xff10.0x6
0b5f98  LAB_0b5f98: bmov r8.0xf,0xff10.0x6
0b5f9c  jmpr cc_N,0x0b5fa8
0b5f9e  jb 0xfdaa.0x9,0x0b5fa8
0b5fa2  jb 0xfdac.0x4,0x0b5fa8
0b5fa6  jmpr cc_UC,0x0b5fac
0b5fa8  LAB_0b5fa8: bset 0xff10.0x6
0b5faa  jmpr cc_UC,0x0b5fae
0b5fac  LAB_0b5fac: bclr 0xff10.0x6
0b5fae  LAB_0b5fae: bmov 0xfd44.0x4,0xff10.0x6
0b5fb2  calls 0x0d4dea
0b5fb6  jb 0xfd9e.0x2,0x0b5fd8
0b5fba  jb 0xfd9e.0x1,0x0b5fd8
0b5fbe  jb 0xfd9e.0x7,0x0b5fd8
0b5fc2  jb 0xfd6a.0x8,0x0b5fd8
0b5fc6  jb 0xfd9e.0x4,0x0b5fd8
0b5fca  jb 0xfd9e.0x5,0x0b5fd8
0b5fce  jb 0xfd58.0x5,0x0b5fd8
0b5fd2  jb 0xfd58.0x6,0x0b5fd8
0b5fd6  jmpr cc_UC,0x0b5fdc
0b5fd8  LAB_0b5fd8: bset 0xff10.0x6
0b5fda  jmpr cc_UC,0x0b5fde
0b5fdc  LAB_0b5fdc: bclr 0xff10.0x6
0b5fde  LAB_0b5fde: bmov r8.0xf,0xff10.0x6
0b5fe2  jmpr cc_N,0x0b6004
0b5fe4  jb 0xfdaa.0x9,0x0b6004
0b5fe8  jb 0xfdaa.0xe,0x0b6004
0b5fec  jb 0xfdac.0x5,0x0b6004
0b5ff0  jb 0xfdaa.0xa,0x0b6004
0b5ff4  movb RL1,0xe326
0b5ff8  jb r1.0x4,0x0b6004
0b5ffc  movb RL2,0xe324
0b6000  jnb r2.0x4,0x0b600a
0b6004  LAB_0b6004: bclr 0xfd44.0x0
0b6006  bclr 0xfd44.0x1
0b6008  jmpr cc_UC,0x0b601a
0b600a  LAB_0b600a: bset 0xfd44.0x1
0b600c  jb 0xfdaa.0xf,0x0b6014
0b6010  jnb 0xfdac.0x1,0x0b6018
0b6014  LAB_0b6014: bclr 0xfd44.0x0
0b6016  jmpr cc_UC,0x0b601a
0b6018  LAB_0b6018: bset 0xfd44.0x0
0b601a  LAB_0b601a: jb 0xfd9e.0x7,0x0b6040
0b601e  jb 0xfd9e.0x6,0x0b6040
0b6022  jb 0xfd6a.0x8,0x0b6040
0b6026  jb 0xfd54.0x4,0x0b6040
0b602a  jb 0xfd56.0xa,0x0b6040
0b602e  jb 0xfd3c.0x1,0x0b6040
0b6032  jb 0xfda4.0x2,0x0b6040
0b6036  jb 0xfd58.0x5,0x0b6040
0b603a  jb 0xfd58.0x6,0x0b6040
0b603e  jmpr cc_UC,0x0b6044
0b6040  LAB_0b6040: bset 0xff10.0x6
0b6042  jmpr cc_UC,0x0b6046
0b6044  LAB_0b6044: bclr 0xff10.0x6
0b6046  LAB_0b6046: bmov r8.0xf,0xff10.0x6
0b604a  jmpr cc_N,0x0b6050
0b604c  jnb 0xfdaa.0x9,0x0b6054
0b6050  LAB_0b6050: bclr 0xfd44.0x2
0b6052  jmpr cc_UC,0x0b6056
0b6054  LAB_0b6054: bset 0xfd44.0x2
0b6056  LAB_0b6056: bclr 0xfd44.0x3
0b6058  jb 0xfda4.0x2,0x0b6066
0b605c  movb RL1,0xcb4f
0b6060  cmpb RL1,0x3b4
0b6064  jmpr cc_NC,0x0b606a
0b6066  LAB_0b6066: bset 0xff10.0x6
0b6068  jmpr cc_UC,0x0b606c
0b606a  LAB_0b606a: bclr 0xff10.0x6
0b606c  LAB_0b606c: bmov r8.0xf,0xff10.0x6
0b6070  jmpr cc_N,0x0b6076
0b6072  jnb 0xfdac.0x4,0x0b607a
0b6076  LAB_0b6076: bset 0xfd44.0x5
0b6078  jmpr cc_UC,0x0b607c
0b607a  LAB_0b607a: bclr 0xfd44.0x5
0b607c  LAB_0b607c: jb 0xfd9e.0x6,0x0b60be
0b6080  jb 0xfd9e.0x7,0x0b60be
0b6084  jb 0xfd54.0x4,0x0b60be
0b6088  jb 0xfd56.0xa,0x0b60be
0b608c  jb 0xfd6a.0x8,0x0b60be
0b6090  jb 0xfda4.0xf,0x0b60be
0b6094  jb 0xfda6.0x1,0x0b60be
0b6098  jb 0xfda6.0x0,0x0b60be
0b609c  jb 0xfda0.0xe,0x0b60be
0b60a0  jb 0xfda0.0xf,0x0b60be
0b60a4  jb 0xfda2.0x0,0x0b60be
0b60a8  jb 0xfda2.0x1,0x0b60be
0b60ac  jb 0xfda0.0xa,0x0b60be
0b60b0  jb 0xfda0.0xb,0x0b60be
0b60b4  jb 0xfda0.0xc,0x0b60be
0b60b8  jb 0xfda0.0xd,0x0b60be
0b60bc  jmpr cc_UC,0x0b60c2
0b60be  LAB_0b60be: bset 0xff10.0x6
0b60c0  jmpr cc_UC,0x0b60c4
0b60c2  LAB_0b60c2: bclr 0xff10.0x6
0b60c4  LAB_0b60c4: bmov r8.0xf,0xff10.0x6
0b60c8  jmpr cc_N,0x0b60ce
0b60ca  jnb 0xfdaa.0x9,0x0b60d2
0b60ce  LAB_0b60ce: bset 0xfd44.0x6
0b60d0  jmpr cc_UC,0x0b60d4
0b60d2  LAB_0b60d2: bclr 0xfd44.0x6
0b60d4  LAB_0b60d4: bclr 0xfd44.0x7
0b60d6  LAB_0b60d6: mov r8,[r0+]
0b60d8  rets
*/
