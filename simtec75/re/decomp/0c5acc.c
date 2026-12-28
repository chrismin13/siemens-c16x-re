// air_model_flags_10ms @ 0c5acc  (330 bytes)

/* PI/adaptation inhibits FD54.10-15; copies the two flap output states (FD7C.3->FD56.4,
   FD7A.2->FD56.7) once their busy bits clear, debounce 702F4/F5/FE/FF all 0 */

void air_model_flags_10ms(void)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  ushort uVar5;
  ushort uVar6;
  ushort uVar7;
  
  if (((v_thr_limp_level & 0x37) == 0) &&
     (((v_air_sens_flags & 4) != 0 || ((v_air_sens_flags & 8) != 0)))) {
    PSW = PSW & 0xffbf;
  }
  else {
    PSW = PSW | 0x40;
  }
  uVar5 = (PSW & 0x40) >> 6;
  uVar1 = uVar5 << 0xc;
  uVar2 = ((DAT_00fda6 & 4) >> 2) << 0xd;
  if (((v_thr_limp_level & 0x34) == 0) &&
     (((v_air_sens_flags & 4) != 0 || ((v_air_sens_flags & 8) != 0)))) {
    PSW = PSW & 0xffbf;
  }
  else {
    PSW = PSW | 0x40;
  }
  uVar6 = (PSW & 0x40) >> 6;
  uVar3 = uVar6 << 10;
  uVar4 = ((DAT_00fda6 & 4) >> 2) << 0xb;
  if ((((((v_air_sens_flags & 4) == 0) && ((v_air_sens_flags & 8) == 0)) || ((v_cru_flags & 2) != 0)
       ) || (((DAT_00fda4 & 8) != 0 || ((DAT_00fd82 & 8) != 0)))) ||
     (((v_flt_present_bits & 2) != 0 || (((DAT_00fda4 & 4) != 0 || (uVar5 != 0)))))) {
    PSW = PSW | 0x40;
  }
  else {
    PSW = PSW & 0xffbf;
  }
  uVar7 = (PSW & 0x40) >> 6;
  uVar5 = v_air_sens_flags & 0xfffe | uVar7;
  if (((((v_air_sens_flags & 4) == 0) && ((v_air_sens_flags & 8) == 0)) &&
      (v_air_pratio < c_baro_adapt_pratio)) ||
     (((uVar6 != 0 || ((v_cru_flags & 2) != 0)) ||
      (((DAT_00fda4 & 8) != 0 || (((DAT_00fd82 & 8) != 0 || ((DAT_00fda4 & 4) != 0)))))))) {
    PSW = PSW | 0x40;
  }
  else {
    PSW = PSW & 0xffbf;
  }
  uVar6 = ((PSW & 0x40) >> 6) << 0xe;
  if ((v_air_sens_flags & 0x10) == 0) {
    if (((DAT_00fd7c & 8) != 0) && ((DAT_00fd7a & 8) == 0)) {
      v_air_swirl_deb = v_air_swirl_deb + 1;
      if (v_air_swirl_deb < c_air_flap_a_deb_on) goto LAB_0c5bae;
      uVar5 = uVar5 | 0x10;
    }
LAB_0c5baa:
    v_air_sens_flags = uVar5;
    v_air_swirl_deb = 0;
    uVar5 = v_air_sens_flags;
  }
  else {
    if (((DAT_00fd7c & 8) != 0) || ((DAT_00fd7a & 8) != 0)) goto LAB_0c5baa;
    v_air_swirl_deb = v_air_swirl_deb + 1;
    if (c_air_flap_a_deb_off <= v_air_swirl_deb) {
      uVar5 = v_air_sens_flags & 0xffee | uVar7;
      goto LAB_0c5baa;
    }
  }
LAB_0c5bae:
  v_air_sens_flags = uVar5;
  if ((v_air_sens_flags & 0x80) == 0) {
    if (((DAT_00fd7a & 4) != 0) && ((DAT_00fd7a & 0x10) == 0)) {
      v_air_vis_deb = v_air_vis_deb + 1;
      if (v_air_vis_deb < c_air_flap_b_deb_on) goto LAB_0c5be8;
      v_air_sens_flags = v_air_sens_flags | 0x80;
    }
LAB_0c5be4:
    v_air_vis_deb = 0;
  }
  else {
    if (((DAT_00fd7a & 4) != 0) || ((DAT_00fd7a & 0x10) != 0)) goto LAB_0c5be4;
    v_air_vis_deb = v_air_vis_deb + 1;
    if (c_air_flap_b_deb_off <= v_air_vis_deb) {
      v_air_sens_flags = v_air_sens_flags & 0xff7f;
      goto LAB_0c5be4;
    }
  }
LAB_0c5be8:
  if ((v_flt_present_bits & 0x10) == 0) {
    if (c_air_maf_en != '\0') goto LAB_0c5c10;
  }
  else if ((c_air_maf_en != '\0') && (c_air_map_en == '\0')) goto LAB_0c5c0a;
  if ((c_air_map_en != '\0') && ((v_flt_present_bits & 0x20) != 0)) {
LAB_0c5c0a:
    v_air_flags = v_air_flags & 0x83ff | uVar1 | uVar2 | uVar3 | uVar4 | uVar6 | 0x8000;
    v_air_sens_flags = v_air_sens_flags | 2;
    return;
  }
LAB_0c5c10:
  v_air_flags = v_air_flags & 0x3ff | uVar1 | uVar2 | uVar3 | uVar4 | uVar6;
  v_air_sens_flags = v_air_sens_flags & 0xfffd;
  return;
}


/* ---- disassembly ----
0c5acc  movb RL1,0xc804
0c5ad0  andb RL1,#0x37
0c5ad4  jmpr cc_NE,0x0c5ae0
0c5ad6  jnb 0xfd56.0x2,0x0c5adc
0c5ada  jmpr cc_UC,0x0c5ae4
0c5adc  LAB_0c5adc: jb 0xfd56.0x3,0x0c5ae4
0c5ae0  LAB_0c5ae0: bset 0xff10.0x6
0c5ae2  jmpr cc_UC,0x0c5ae6
0c5ae4  LAB_0c5ae4: bclr 0xff10.0x6
0c5ae6  LAB_0c5ae6: bmov 0xfd54.0xc,0xff10.0x6
0c5aea  bmov 0xfd54.0xd,0xfda6.0x2
0c5aee  movb RL1,0xc804
0c5af2  andb RL1,#0x34
0c5af6  jmpr cc_NE,0x0c5b02
0c5af8  jnb 0xfd56.0x2,0x0c5afe
0c5afc  jmpr cc_UC,0x0c5b06
0c5afe  LAB_0c5afe: jb 0xfd56.0x3,0x0c5b06
0c5b02  LAB_0c5b02: bset 0xff10.0x6
0c5b04  jmpr cc_UC,0x0c5b08
0c5b06  LAB_0c5b06: bclr 0xff10.0x6
0c5b08  LAB_0c5b08: bmov 0xfd54.0xa,0xff10.0x6
0c5b0c  bmov 0xfd54.0xb,0xfda6.0x2
0c5b10  jnb 0xfd56.0x2,0x0c5b16
0c5b14  jmpr cc_UC,0x0c5b1c
0c5b16  LAB_0c5b16: jb 0xfd56.0x3,0x0c5b1c
0c5b1a  jmpr cc_UC,0x0c5b36
0c5b1c  LAB_0c5b1c: jb 0xfd3c.0x1,0x0c5b36
0c5b20  jb 0xfda4.0x3,0x0c5b36
0c5b24  jb 0xfd82.0x3,0x0c5b36
0c5b28  jb 0xfd9e.0x1,0x0c5b36
0c5b2c  jb 0xfda4.0x2,0x0c5b36
0c5b30  jb 0xfd54.0xc,0x0c5b36
0c5b34  jmpr cc_UC,0x0c5b3a
0c5b36  LAB_0c5b36: bset 0xff10.0x6
0c5b38  jmpr cc_UC,0x0c5b3c
0c5b3a  LAB_0c5b3a: bclr 0xff10.0x6
0c5b3c  LAB_0c5b3c: bmov 0xfd56.0x0,0xff10.0x6
0c5b40  jnb 0xfd56.0x2,0x0c5b46
0c5b44  jmpr cc_UC,0x0c5b54
0c5b46  LAB_0c5b46: jb 0xfd56.0x3,0x0c5b54
0c5b4a  mov r12,0xd6fe
0c5b4e  cmp r12,0x6a2
0c5b52  jmpr cc_C,0x0c5b6a
0c5b54  LAB_0c5b54: jb 0xfd54.0xa,0x0c5b6a
0c5b58  jb 0xfd3c.0x1,0x0c5b6a
0c5b5c  jb 0xfda4.0x3,0x0c5b6a
0c5b60  jb 0xfd82.0x3,0x0c5b6a
0c5b64  jb 0xfda4.0x2,0x0c5b6a
0c5b68  jmpr cc_UC,0x0c5b6e
0c5b6a  LAB_0c5b6a: bset 0xff10.0x6
0c5b6c  jmpr cc_UC,0x0c5b70
0c5b6e  LAB_0c5b6e: bclr 0xff10.0x6
0c5b70  LAB_0c5b70: bmov 0xfd54.0xe,0xff10.0x6
0c5b74  jb 0xfd56.0x4,0x0c5b92
0c5b78  jnb 0xfd7c.0x3,0x0c5baa
0c5b7c  jb 0xfd7a.0x3,0x0c5baa
0c5b80  subb 0xca85,0xff1e
0c5b84  movb RL1,0xca85
0c5b88  cmpb RL1,0x2fe
0c5b8c  jmpr cc_C,0x0c5bae
0c5b8e  bset 0xfd56.0x4
0c5b90  jmpr cc_UC,0x0c5baa
0c5b92  LAB_0c5b92: jb 0xfd7c.0x3,0x0c5baa
0c5b96  jb 0xfd7a.0x3,0x0c5baa
0c5b9a  subb 0xca85,0xff1e
0c5b9e  movb RL1,0xca85
0c5ba2  cmpb RL1,0x2ff
0c5ba6  jmpr cc_C,0x0c5bae
0c5ba8  bclr 0xfd56.0x4
0c5baa  LAB_0c5baa: movb 0xca85,0xff1c
0c5bae  LAB_0c5bae: jb 0xfd56.0x7,0x0c5bcc
0c5bb2  jnb 0xfd7a.0x2,0x0c5be4
0c5bb6  jb 0xfd7a.0x4,0x0c5be4
0c5bba  subb 0xca8c,0xff1e
0c5bbe  movb RL1,0xca8c
0c5bc2  cmpb RL1,0x2f4
0c5bc6  jmpr cc_C,0x0c5be8
0c5bc8  bset 0xfd56.0x7
0c5bca  jmpr cc_UC,0x0c5be4
0c5bcc  LAB_0c5bcc: jb 0xfd7a.0x2,0x0c5be4
0c5bd0  jb 0xfd7a.0x4,0x0c5be4
0c5bd4  subb 0xca8c,0xff1e
0c5bd8  movb RL1,0xca8c
0c5bdc  cmpb RL1,0x2f5
0c5be0  jmpr cc_C,0x0c5be8
0c5be2  bclr 0xfd56.0x7
0c5be4  LAB_0c5be4: movb 0xca8c,0xff1c
0c5be8  LAB_0c5be8: jnb 0xfd9e.0x4,0x0c5bfa
0c5bec  movb RL1,0x4a5
0c5bf0  jmpr cc_EQ,0x0c5c00
0c5bf2  movb RL2,0x4a7
0c5bf6  jmpr cc_EQ,0x0c5c0a
0c5bf8  jmpr cc_UC,0x0c5c00
0c5bfa  LAB_0c5bfa: movb RL1,0x4a5
0c5bfe  jmpr cc_NE,0x0c5c10
0c5c00  LAB_0c5c00: movb RL1,0x4a7
0c5c04  jmpr cc_EQ,0x0c5c10
0c5c06  jnb 0xfd9e.0x5,0x0c5c10
0c5c0a  LAB_0c5c0a: bset 0xfd54.0xf
0c5c0c  bset 0xfd56.0x1
0c5c0e  rets
0c5c10  LAB_0c5c10: bclr 0xfd54.0xf
0c5c12  bclr 0xfd56.0x1
0c5c14  rets
*/
