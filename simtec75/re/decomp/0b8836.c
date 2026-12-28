// diag_svc_aa @ 0b8836  (1226 bytes)

/* WARNING: Type propagation algorithm not settling */
/* GMLAN $AA ReadDataByPacketIdentifier handler: rate 00 stop/remove, 01 one-shot (<=20), 02 slow (1
   Hz), 04 fast (10 Hz) into 16-slot buffer 0xC8B8; no positive response for periodic; unknown DPID
   -> NRC 0x31 */

void diag_svc_aa(void)

{
  char cVar1;
  ushort uVar2;
  ushort uVar3;
  byte bVar4;
  byte bVar5;
  byte bVar6;
  ushort uVar7;
  
  v_diag_nrc = '\0';
  uVar7 = v_diag_req_ptr + 1;
  cVar1 = *(char *)((uint3)(v_diag_req_ptr & 0x3fff) + 0x70000);
  if (cVar1 == '\0') {
    if ((2 < v_diag_len) && (v_diag_len < 0x13)) {
      bVar6 = 0;
      uVar3 = v_diag_len - 2;
      if (v_diag_len != 2) {
        do {
          bVar4 = DAT_00c8c9;
          DAT_00c8e0 = *(char *)((uint3)(uVar7 + bVar6 & 0x3fff) + 0x70000);
          if ((v_dpid_flags & 0x40) != 0) {
            v_dpid_flags = v_dpid_flags & 0xbf;
            DAT_00fd48 = DAT_00fd48 & 0xefff;
            bVar5 = 0xf;
            if (DAT_00c8c9 < 0xf) {
              do {
                uVar2 = bVar5 + 0xc8b8;
                if (*(char *)((uint3)(uVar2 & 0x3fff) + 0x70000) == DAT_00c8e0) {
                  DAT_00fd48 = DAT_00fd48 | 0x1000;
                  DAT_00c8c9 = DAT_00c8c9 + 1;
                  *(undefined1 *)((uint3)(uVar2 & 0x3fff) + 0x70000) = 0;
                }
                if ((DAT_00fd48 & 0x1000) != 0) {
                  *(undefined1 *)((uint3)(uVar2 & 0x3fff) + 0x70000) = (&v_vmax_nvm)[(ushort)bVar5];
                }
                bVar5 = bVar5 - 1;
              } while (bVar4 < bVar5);
            }
            v_dpid_flags = v_dpid_flags | 0x40;
          }
          bVar4 = DAT_00c8c8;
          if ((v_dpid_flags & 0x80) != 0) {
            v_dpid_flags = v_dpid_flags & 0x7f;
            DAT_00fd48 = DAT_00fd48 & 0xf7ff;
            bVar5 = 0;
            if (DAT_00c8c8 != 0) {
              do {
                uVar2 = bVar5 + 0xc8b8;
                if (*(char *)((uint3)(uVar2 & 0x3fff) + 0x70000) == DAT_00c8e0) {
                  DAT_00fd48 = DAT_00fd48 | 0x800;
                  *(undefined1 *)((uint3)(uVar2 & 0x3fff) + 0x70000) = 0;
                  DAT_00c8c8 = DAT_00c8c8 - 1;
                }
                if ((DAT_00fd48 & 0x800) != 0) {
                  *(undefined1 *)((uint3)(uVar2 & 0x3fff) + 0x70000) = (&DAT_00c8b9)[(ushort)bVar5];
                }
                bVar5 = bVar5 + 1;
              } while (bVar5 < bVar4);
            }
            v_dpid_flags = v_dpid_flags | 0x80;
          }
          bVar6 = bVar6 + 1;
        } while (bVar6 < uVar3);
      }
      DAT_00fd02 = DAT_00fd02 | 0x40;
      DAT_00fd48 = DAT_00fd48 | 0x2000;
      return;
    }
    if (v_diag_len == 2) {
      DAT_00fd02 = DAT_00fd02 | 0x40;
      DAT_00fd48 = DAT_00fd48 | 0x2000;
      diag_dpid_sched_reset();
      bVar6 = 0;
      do {
        (&v_dpid_periodic)[bVar6] = 0;
        bVar6 = bVar6 + 1;
      } while (bVar6 < 0x10);
      return;
    }
  }
  else if (cVar1 == '\x01') {
    bVar6 = lib_sub_sat_u8(v_diag_len,2);
    if ((bVar6 < 0x15) && (bVar6 != 0)) {
      DAT_00c8ca = 0;
      while ((bVar6 != 0 && (v_diag_nrc == '\0'))) {
        bVar6 = bVar6 - 1;
        uVar3 = uVar7 & 0x3fff;
        uVar7 = uVar7 + 1;
        DAT_00c8e0 = *(char *)((uint3)uVar3 + 0x70000);
        bVar4 = 0;
        cVar1 = cRam0915f6;
        while ((DAT_00c8e0 != cVar1 && (v_diag_nrc == '\0'))) {
          if (*(char *)((uint3)bVar4 * 0x10 + 0x915f6) == -1) {
            v_diag_nrc = '1';
          }
          else {
            bVar4 = bVar4 + 1;
          }
          cVar1 = *(char *)((uint3)bVar4 * 0x10 + 0x915f6);
        }
        if (v_diag_nrc == '\0') {
          (&v_dpid_oneshot)[DAT_00c8ca] = DAT_00c8e0;
          DAT_00c8ca = DAT_00c8ca + 1;
        }
      }
      if (v_diag_nrc != '\0') {
        return;
      }
      v_dpid_flags = v_dpid_flags | 0x20;
      DAT_00fd02 = DAT_00fd02 | 0x40;
      return;
    }
  }
  else if (cVar1 == '\x02') {
    bVar6 = lib_sub_sat_u8(v_diag_len,2);
    if (((short)(ushort)bVar6 <= (short)((DAT_00c8c9 + 1) - (ushort)DAT_00c8c8)) &&
       (bVar4 = DAT_00c8c9, bVar6 != 0)) {
      while ((DAT_00c8c9 = bVar4, bVar6 != 0 && (v_diag_nrc == '\0'))) {
        bVar6 = bVar6 - 1;
        uVar3 = uVar7 & 0x3fff;
        uVar7 = uVar7 + 1;
        DAT_00c8e0 = *(char *)((uint3)uVar3 + 0x70000);
        bVar5 = 0;
        cVar1 = cRam0915f6;
        while ((DAT_00c8e0 != cVar1 && (v_diag_nrc == '\0'))) {
          if (*(char *)((uint3)bVar5 * 0x10 + 0x915f6) == -1) {
            v_diag_nrc = '1';
          }
          else {
            bVar5 = bVar5 + 1;
          }
          cVar1 = *(char *)((uint3)bVar5 * 0x10 + 0x915f6);
        }
        if ((bVar4 + 1 == DAT_00c8c8 - 1) || (v_diag_nrc != '\0')) {
          v_diag_nrc = '1';
        }
        else {
          if ((v_dpid_flags & 0x40) != 0) {
            v_dpid_flags = v_dpid_flags & 0xbf;
            DAT_00fd48 = DAT_00fd48 & 0xefff;
            uVar3 = 0xf;
            if (bVar4 < 0xf) {
              do {
                uVar2 = uVar3 + 0xc8b8;
                if (*(char *)((uint3)(uVar2 & 0x3fff) + 0x70000) == DAT_00c8e0) {
                  DAT_00fd48 = DAT_00fd48 | 0x1000;
                  DAT_00c8c9 = DAT_00c8c9 + 1;
                  *(undefined1 *)((uint3)(uVar2 & 0x3fff) + 0x70000) = 0;
                }
                if ((DAT_00fd48 & 0x1000) != 0) {
                  *(undefined1 *)((uint3)(uVar2 & 0x3fff) + 0x70000) = (&v_vmax_nvm)[uVar3];
                }
                bVar5 = (char)uVar3 - 1;
                uVar3 = (ushort)bVar5;
              } while (bVar4 < bVar5);
            }
            v_dpid_flags = v_dpid_flags | 0x40;
          }
          bVar4 = DAT_00c8c8;
          if ((v_dpid_flags & 0x80) != 0) {
            v_dpid_flags = v_dpid_flags & 0x7f;
            DAT_00fd48 = DAT_00fd48 & 0xf7ff;
            uVar3 = 0;
            if (DAT_00c8c8 != 0) {
              do {
                uVar2 = uVar3 + 0xc8b8;
                if (*(char *)((uint3)(uVar2 & 0x3fff) + 0x70000) == DAT_00c8e0) {
                  DAT_00fd48 = DAT_00fd48 | 0x800;
                  *(undefined1 *)((uint3)(uVar2 & 0x3fff) + 0x70000) = 0;
                  DAT_00c8c8 = DAT_00c8c8 - 1;
                }
                if ((DAT_00fd48 & 0x800) != 0) {
                  *(undefined1 *)((uint3)(uVar2 & 0x3fff) + 0x70000) = (&DAT_00c8b9)[uVar3];
                }
                bVar5 = (char)uVar3 + 1;
                uVar3 = (ushort)bVar5;
              } while (bVar5 < bVar4);
            }
            v_dpid_flags = v_dpid_flags | 0x80;
          }
          (&v_dpid_periodic)[DAT_00c8c9] = DAT_00c8e0;
          bVar4 = DAT_00c8c9;
          if (DAT_00c8c9 != 0) {
            bVar4 = DAT_00c8c9 - 1;
          }
        }
      }
      if (v_diag_nrc != '\0') {
        return;
      }
      v_dpid_flags = v_dpid_flags | 0x40;
      DAT_00fd48 = DAT_00fd48 | 0x400;
      uVar7 = DAT_00fd02;
LAB_0b8cde:
      DAT_00fd02 = uVar7 | 0x40;
      if ((uVar7 & 0x400) != 0) {
        v_diag_nrc = '\0';
        return;
      }
      v_diag_nrc = '\0';
      DAT_00f604 = DAT_00f42e;
      DAT_00fd02 = uVar7 | 0x440;
      return;
    }
  }
  else if (cVar1 == '\x04') {
    bVar6 = lib_sub_sat_u8(v_diag_len,2);
    if (((short)(ushort)bVar6 <= (short)((DAT_00c8c9 + 1) - (ushort)DAT_00c8c8)) &&
       (bVar4 = DAT_00c8c9, bVar6 != 0)) {
      while ((DAT_00c8c9 = bVar4, bVar6 != 0 && (v_diag_nrc == '\0'))) {
        bVar6 = bVar6 - 1;
        uVar3 = uVar7 & 0x3fff;
        uVar7 = uVar7 + 1;
        DAT_00c8e0 = *(char *)((uint3)uVar3 + 0x70000);
        bVar5 = 0;
        cVar1 = cRam0915f6;
        while ((DAT_00c8e0 != cVar1 && (v_diag_nrc == '\0'))) {
          if (*(char *)((uint3)bVar5 * 0x10 + 0x915f6) == -1) {
            v_diag_nrc = '1';
          }
          else {
            bVar5 = bVar5 + 1;
          }
          cVar1 = *(char *)((uint3)bVar5 * 0x10 + 0x915f6);
        }
        if ((bVar4 + 1 == DAT_00c8c8 - 1) || (v_diag_nrc != '\0')) {
          v_diag_nrc = '1';
        }
        else {
          if ((v_dpid_flags & 0x40) != 0) {
            v_dpid_flags = v_dpid_flags & 0xbf;
            DAT_00fd48 = DAT_00fd48 & 0xefff;
            uVar3 = 0xf;
            if (bVar4 < 0xf) {
              do {
                uVar2 = uVar3 + 0xc8b8;
                if (*(char *)((uint3)(uVar2 & 0x3fff) + 0x70000) == DAT_00c8e0) {
                  DAT_00fd48 = DAT_00fd48 | 0x1000;
                  DAT_00c8c9 = DAT_00c8c9 + 1;
                  *(undefined1 *)((uint3)(uVar2 & 0x3fff) + 0x70000) = 0;
                }
                if ((DAT_00fd48 & 0x1000) != 0) {
                  *(undefined1 *)((uint3)(uVar2 & 0x3fff) + 0x70000) = (&v_vmax_nvm)[uVar3];
                }
                bVar5 = (char)uVar3 - 1;
                uVar3 = (ushort)bVar5;
              } while (bVar4 < bVar5);
            }
            v_dpid_flags = v_dpid_flags | 0x40;
          }
          bVar4 = DAT_00c8c8;
          if ((v_dpid_flags & 0x80) != 0) {
            v_dpid_flags = v_dpid_flags & 0x7f;
            DAT_00fd48 = DAT_00fd48 & 0xf7ff;
            uVar3 = 0;
            if (DAT_00c8c8 != 0) {
              do {
                uVar2 = uVar3 + 0xc8b8;
                if (*(char *)((uint3)(uVar2 & 0x3fff) + 0x70000) == DAT_00c8e0) {
                  DAT_00fd48 = DAT_00fd48 | 0x800;
                  *(undefined1 *)((uint3)(uVar2 & 0x3fff) + 0x70000) = 0;
                  DAT_00c8c8 = DAT_00c8c8 - 1;
                }
                if ((DAT_00fd48 & 0x800) != 0) {
                  *(undefined1 *)((uint3)(uVar2 & 0x3fff) + 0x70000) = (&DAT_00c8b9)[uVar3];
                }
                bVar5 = (char)uVar3 + 1;
                uVar3 = (ushort)bVar5;
              } while (bVar5 < bVar4);
            }
            v_dpid_flags = v_dpid_flags | 0x80;
          }
          (&v_dpid_periodic)[DAT_00c8c8] = DAT_00c8e0;
          bVar4 = DAT_00c8c9;
          if (DAT_00c8c8 < 0xf) {
            DAT_00c8c8 = DAT_00c8c8 + 1;
          }
        }
      }
      if (v_diag_nrc != '\0') {
        return;
      }
      v_dpid_flags = v_dpid_flags | 0x80;
      DAT_00fd48 = DAT_00fd48 | 0x200;
      uVar7 = DAT_00fd02;
      goto LAB_0b8cde;
    }
  }
  else {
    diag_dpid_sched_reset();
  }
  v_diag_nrc = 0x12;
  return;
}


/* ---- disassembly ----
0b8836  mov [-r0],r8
0b8838  mov [-r0],r6
0b883a  mov r8,0xf422
0b883e  movb 0xf435,0xff1c
0b8842  movb RL1,[r8+]
0b8844  jmpr cc_EQ,0x0b885c
0b8846  cmpb RL1,#0x1
0b8848  jmpa cc_EQ,0x0b8958
0b884c  cmpb RL1,#0x2
0b884e  jmpa cc_EQ,0x0b89fa
0b8852  cmpb RL1,#0x4
0b8854  jmpa cc_EQ,0x0b8b6e
0b8858  jmpa cc_UC,0x0b8cee
0b885c  LAB_0b885c: mov r6,0xf428
0b8860  cmp r6,#0x2
0b8862  jmpa cc_ULE,0x0b8930
0b8866  cmp r6,#0x12
0b886a  jmpa cc_UGT,0x0b8930
0b886e  movb RL3,#0x0
0b8870  mov r14,r6
0b8872  sub r14,#0x2
0b8874  cmp r14,#0x0
0b8876  jmpa cc_ULE,0x0b8928
0b887a  LAB_0b887a: movbz r6,RL3
0b887c  mov r12,r8
0b887e  add r12,r6
0b8880  movb 0xc8e0,[r12]
0b8884  movb RL6,0xd0d2
0b8888  jnb r6.0x6,0x0b88d2
0b888c  movb RL1,#0xbf
0b8890  andb 0xd0d2,RL1
0b8894  bclr 0xfd48.0xc
0b8896  movb RL2,0xc8c9
0b889a  movb RL1,#0xf
0b889c  cmpb RL1,RL2
0b889e  jmpr cc_ULE,0x0b88ca
0b88a0  LAB_0b88a0: mov r12,#0xc8b8
0b88a4  movbz r13,RL1
0b88a6  add r12,r13
0b88a8  movb RL6,[r12]
0b88aa  cmpb RL6,0xc8e0
0b88ae  jmpr cc_NE,0x0b88ba
0b88b0  bset 0xfd48.0xc
0b88b2  subb 0xc8c9,0xff1e
0b88b6  movb RL6,#0x0
0b88b8  movb [r12],RL6
0b88ba  LAB_0b88ba: jnb 0xfd48.0xc,0x0b88c4
0b88be  movb RL6,[r13+#0xc8b7]
0b88c2  movb [r12],RL6
0b88c4  LAB_0b88c4: subb RL1,#0x1
0b88c6  cmpb RL1,RL2
0b88c8  jmpr cc_UGT,0x0b88a0
0b88ca  LAB_0b88ca: movb RL6,#0x40
0b88ce  orb 0xd0d2,RL6
0b88d2  LAB_0b88d2: movb RL6,0xd0d2
0b88d6  jnb r6.0x7,0x0b8920
0b88da  movb RL1,#0x7f
0b88de  andb 0xd0d2,RL1
0b88e2  bclr 0xfd48.0xb
0b88e4  movb RL2,0xc8c8
0b88e8  movb RL1,#0x0
0b88ea  cmpb RL2,#0x0
0b88ec  jmpr cc_ULE,0x0b8918
0b88ee  LAB_0b88ee: mov r12,#0xc8b8
0b88f2  movbz r13,RL1
0b88f4  add r12,r13
0b88f6  movb RL6,[r12]
0b88f8  cmpb RL6,0xc8e0
0b88fc  jmpr cc_NE,0x0b8908
0b88fe  bset 0xfd48.0xb
0b8900  movb RL6,#0x0
0b8902  movb [r12],RL6
0b8904  addb 0xc8c8,0xff1e
0b8908  LAB_0b8908: jnb 0xfd48.0xb,0x0b8912
0b890c  movb RL6,[r13+#0xc8b9]
0b8910  movb [r12],RL6
0b8912  LAB_0b8912: addb RL1,#0x1
0b8914  cmpb RL1,RL2
0b8916  jmpr cc_C,0x0b88ee
0b8918  LAB_0b8918: movb RL6,#0x80
0b891c  orb 0xd0d2,RL6
0b8920  LAB_0b8920: addb RL3,#0x1
0b8922  movbz r6,RL3
0b8924  cmp r14,r6
0b8926  jmpr cc_UGT,0x0b887a
0b8928  LAB_0b8928: bset 0xfd02.0x6
0b892a  bset 0xfd48.0xd
0b892c  jmpa cc_UC,0x0b8cfa
0b8930  LAB_0b8930: mov r8,0xf428
0b8934  cmp r8,#0x2
0b8936  jmpa cc_NE,0x0b8cf2
0b893a  bset 0xfd02.0x6
0b893c  bset 0xfd48.0xd
0b893e  calls 0x0b8812
0b8942  movb RL1,#0x0
0b8944  LAB_0b8944: movb RL6,#0x0
0b8946  movbz r8,RL1
0b8948  movb [r8+#0xc8b8],RL6
0b894c  addb RL1,#0x1
0b894e  cmpb RL1,#0x10
0b8952  jmpr cc_C,0x0b8944
0b8954  jmpa cc_UC,0x0b8cfa
0b8958  LAB_0b8958: mov r12,0xf428
0b895c  mov r13,#0x2
0b895e  calls 0x0a4e94
0b8962  movb RL6,RL4
0b8964  cmpb RL6,#0x14
0b8968  jmpa cc_UGT,0x0b8cf2
0b896c  cmpb RL6,#0x0
0b896e  jmpa cc_EQ,0x0b8cf2
0b8972  movb 0xc8ca,0xff1c
0b8976  cmpb RL6,#0x0
0b8978  jmpr cc_EQ,0x0b89e4
0b897a  movb RL1,0xf435
0b897e  jmpr cc_NE,0x0b89e4
0b8980  LAB_0b8980: subb RL6,#0x1
0b8982  movb RL1,[r8+]
0b8984  movb 0xc8e0,RL1
0b8988  movb RL3,#0x0
0b898a  cmpb RL1,0x95f6
0b898e  jmpr cc_EQ,0x0b89c4
0b8990  movb RL2,0xf435
0b8994  jmpr cc_NE,0x0b89c4
0b8996  LAB_0b8996: movbz r12,RL3
0b8998  shl r12,#0x4
0b899a  movb RL1,[r12+#0x95f6]
0b899e  cmpb RL1,#0xff
0b89a2  jmpr cc_NE,0x0b89ae
0b89a4  movb RL1,#0x31
0b89a8  movb 0xf435,RL1
0b89ac  jmpr cc_UC,0x0b89b0
0b89ae  LAB_0b89ae: addb RL3,#0x1
0b89b0  LAB_0b89b0: movbz r12,RL3
0b89b2  shl r12,#0x4
0b89b4  movb RL1,[r12+#0x95f6]
0b89b8  cmpb RL1,0xc8e0
0b89bc  jmpr cc_EQ,0x0b89c4
0b89be  movb RL1,0xf435
0b89c2  jmpr cc_EQ,0x0b8996
0b89c4  LAB_0b89c4: movb RL1,0xf435
0b89c8  jmpr cc_NE,0x0b89da
0b89ca  movb RL2,0xc8e0
0b89ce  movbz r12,0xc8ca
0b89d2  movb [r12+#0xc8cb],RL2
0b89d6  subb 0xc8ca,0xff1e
0b89da  LAB_0b89da: cmpb RL6,#0x0
0b89dc  jmpr cc_EQ,0x0b89e4
0b89de  movb RL1,0xf435
0b89e2  jmpr cc_EQ,0x0b8980
0b89e4  LAB_0b89e4: movb RL6,0xf435
0b89e8  jmpa cc_NE,0x0b8cfa
0b89ec  movb RL1,#0x20
0b89f0  orb 0xd0d2,RL1
0b89f4  bset 0xfd02.0x6
0b89f6  jmpa cc_UC,0x0b8cfa
0b89fa  LAB_0b89fa: mov r12,0xf428
0b89fe  mov r13,#0x2
0b8a00  calls 0x0a4e94
0b8a04  movb RL6,RL4
0b8a06  movbz r12,0xc8c9
0b8a0a  add r12,#0x1
0b8a0c  movbz r13,0xc8c8
0b8a10  sub r12,r13
0b8a12  movbz r13,RL6
0b8a14  cmp r12,r13
0b8a16  jmpa cc_SLT,0x0b8cf2
0b8a1a  cmpb RL6,#0x0
0b8a1c  jmpa cc_EQ,0x0b8cf2
0b8a20  cmpb RL6,#0x0
0b8a22  jmpa cc_EQ,0x0b8b56
0b8a26  movb RL1,0xf435
0b8a2a  jmpa cc_NE,0x0b8b56
0b8a2e  LAB_0b8a2e: subb RL6,#0x1
0b8a30  movb RL1,[r8+]
0b8a32  movb 0xc8e0,RL1
0b8a36  movb RL3,#0x0
0b8a38  cmpb RL1,0x95f6
0b8a3c  jmpr cc_EQ,0x0b8a72
0b8a3e  movb RL2,0xf435
0b8a42  jmpr cc_NE,0x0b8a72
0b8a44  LAB_0b8a44: movbz r12,RL3
0b8a46  shl r12,#0x4
0b8a48  movb RL1,[r12+#0x95f6]
0b8a4c  cmpb RL1,#0xff
0b8a50  jmpr cc_NE,0x0b8a5c
0b8a52  movb RL1,#0x31
0b8a56  movb 0xf435,RL1
0b8a5a  jmpr cc_UC,0x0b8a5e
0b8a5c  LAB_0b8a5c: addb RL3,#0x1
0b8a5e  LAB_0b8a5e: movbz r12,RL3
0b8a60  shl r12,#0x4
0b8a62  movb RL1,[r12+#0x95f6]
0b8a66  cmpb RL1,0xc8e0
0b8a6a  jmpr cc_EQ,0x0b8a72
0b8a6c  movb RL1,0xf435
0b8a70  jmpr cc_EQ,0x0b8a44
0b8a72  LAB_0b8a72: movbz r12,0xc8c9
0b8a76  add r12,#0x1
0b8a78  movbz r13,0xc8c8
0b8a7c  sub r13,#0x1
0b8a7e  cmp r12,r13
0b8a80  jmpa cc_EQ,0x0b8b42
0b8a84  movb RL1,0xf435
0b8a88  jmpa cc_NE,0x0b8b42
0b8a8c  movb RL2,0xd0d2
0b8a90  jnb r2.0x6,0x0b8ada
0b8a94  movb RL3,#0xbf
0b8a98  andb 0xd0d2,RL3
0b8a9c  bclr 0xfd48.0xc
0b8a9e  movb RL2,0xc8c9
0b8aa2  movb RL1,#0xf
0b8aa4  cmpb RL1,RL2
0b8aa6  jmpr cc_ULE,0x0b8ad2
0b8aa8  LAB_0b8aa8: mov r12,#0xc8b8
0b8aac  movbz r13,RL1
0b8aae  add r12,r13
0b8ab0  movb RL3,[r12]
0b8ab2  cmpb RL3,0xc8e0
0b8ab6  jmpr cc_NE,0x0b8ac2
0b8ab8  bset 0xfd48.0xc
0b8aba  subb 0xc8c9,0xff1e
0b8abe  movb RL3,#0x0
0b8ac0  movb [r12],RL3
0b8ac2  LAB_0b8ac2: jnb 0xfd48.0xc,0x0b8acc
0b8ac6  movb RL3,[r13+#0xc8b7]
0b8aca  movb [r12],RL3
0b8acc  LAB_0b8acc: subb RL1,#0x1
0b8ace  cmpb RL1,RL2
0b8ad0  jmpr cc_UGT,0x0b8aa8
0b8ad2  LAB_0b8ad2: movb RL1,#0x40
0b8ad6  orb 0xd0d2,RL1
0b8ada  LAB_0b8ada: movb RL1,0xd0d2
0b8ade  jnb r1.0x7,0x0b8b28
0b8ae2  movb RL2,#0x7f
0b8ae6  andb 0xd0d2,RL2
0b8aea  bclr 0xfd48.0xb
0b8aec  movb RL2,0xc8c8
0b8af0  movb RL1,#0x0
0b8af2  cmpb RL2,#0x0
0b8af4  jmpr cc_ULE,0x0b8b20
0b8af6  LAB_0b8af6: mov r12,#0xc8b8
0b8afa  movbz r13,RL1
0b8afc  add r12,r13
0b8afe  movb RL3,[r12]
0b8b00  cmpb RL3,0xc8e0
0b8b04  jmpr cc_NE,0x0b8b10
0b8b06  bset 0xfd48.0xb
0b8b08  movb RL3,#0x0
0b8b0a  movb [r12],RL3
0b8b0c  addb 0xc8c8,0xff1e
0b8b10  LAB_0b8b10: jnb 0xfd48.0xb,0x0b8b1a
0b8b14  movb RL3,[r13+#0xc8b9]
0b8b18  movb [r12],RL3
0b8b1a  LAB_0b8b1a: addb RL1,#0x1
0b8b1c  cmpb RL1,RL2
0b8b1e  jmpr cc_C,0x0b8af6
0b8b20  LAB_0b8b20: movb RL1,#0x80
0b8b24  orb 0xd0d2,RL1
0b8b28  LAB_0b8b28: movb RL1,0xc8e0
0b8b2c  movbz r12,0xc8c9
0b8b30  movb [r12+#0xc8b8],RL1
0b8b34  movb RL1,0xc8c9
0b8b38  cmpb RL1,#0x0
0b8b3a  jmpr cc_ULE,0x0b8b4a
0b8b3c  addb 0xc8c9,0xff1e
0b8b40  jmpr cc_UC,0x0b8b4a
0b8b42  LAB_0b8b42: movb RL1,#0x31
0b8b46  movb 0xf435,RL1
0b8b4a  LAB_0b8b4a: cmpb RL6,#0x0
0b8b4c  jmpr cc_EQ,0x0b8b56
0b8b4e  movb RL1,0xf435
0b8b52  jmpa cc_EQ,0x0b8a2e
0b8b56  LAB_0b8b56: movb RL6,0xf435
0b8b5a  jmpa cc_NE,0x0b8cfa
0b8b5e  movb RL1,#0x40
0b8b62  orb 0xd0d2,RL1
0b8b66  bset 0xfd02.0x6
0b8b68  bset 0xfd48.0xa
0b8b6a  jmpa cc_UC,0x0b8cde
0b8b6e  LAB_0b8b6e: mov r12,0xf428
0b8b72  mov r13,#0x2
0b8b74  calls 0x0a4e94
0b8b78  movb RL6,RL4
0b8b7a  movbz r12,0xc8c9
0b8b7e  add r12,#0x1
0b8b80  movbz r13,0xc8c8
0b8b84  sub r12,r13
0b8b86  movbz r13,RL6
0b8b88  cmp r12,r13
0b8b8a  jmpa cc_SLT,0x0b8cf2
0b8b8e  cmpb RL6,#0x0
0b8b90  jmpa cc_EQ,0x0b8cf2
0b8b94  cmpb RL6,#0x0
0b8b96  jmpa cc_EQ,0x0b8ccc
0b8b9a  movb RL1,0xf435
0b8b9e  jmpa cc_NE,0x0b8ccc
0b8ba2  LAB_0b8ba2: subb RL6,#0x1
0b8ba4  movb RL1,[r8+]
0b8ba6  movb 0xc8e0,RL1
0b8baa  movb RL3,#0x0
0b8bac  cmpb RL1,0x95f6
0b8bb0  jmpr cc_EQ,0x0b8be6
0b8bb2  movb RL2,0xf435
0b8bb6  jmpr cc_NE,0x0b8be6
0b8bb8  LAB_0b8bb8: movbz r12,RL3
0b8bba  shl r12,#0x4
0b8bbc  movb RL1,[r12+#0x95f6]
0b8bc0  cmpb RL1,#0xff
0b8bc4  jmpr cc_NE,0x0b8bd0
0b8bc6  movb RL1,#0x31
0b8bca  movb 0xf435,RL1
0b8bce  jmpr cc_UC,0x0b8bd2
0b8bd0  LAB_0b8bd0: addb RL3,#0x1
0b8bd2  LAB_0b8bd2: movbz r12,RL3
0b8bd4  shl r12,#0x4
0b8bd6  movb RL1,[r12+#0x95f6]
0b8bda  cmpb RL1,0xc8e0
0b8bde  jmpr cc_EQ,0x0b8be6
0b8be0  movb RL1,0xf435
0b8be4  jmpr cc_EQ,0x0b8bb8
0b8be6  LAB_0b8be6: movbz r12,0xc8c9
0b8bea  add r12,#0x1
0b8bec  movbz r13,0xc8c8
0b8bf0  sub r13,#0x1
0b8bf2  cmp r12,r13
0b8bf4  jmpa cc_EQ,0x0b8cb8
0b8bf8  movb RL1,0xf435
0b8bfc  jmpa cc_NE,0x0b8cb8
0b8c00  movb RL2,0xd0d2
0b8c04  jnb r2.0x6,0x0b8c4e
0b8c08  movb RL3,#0xbf
0b8c0c  andb 0xd0d2,RL3
0b8c10  bclr 0xfd48.0xc
0b8c12  movb RL2,0xc8c9
0b8c16  movb RL1,#0xf
0b8c18  cmpb RL1,RL2
0b8c1a  jmpr cc_ULE,0x0b8c46
0b8c1c  LAB_0b8c1c: mov r12,#0xc8b8
0b8c20  movbz r13,RL1
0b8c22  add r12,r13
0b8c24  movb RL3,[r12]
0b8c26  cmpb RL3,0xc8e0
0b8c2a  jmpr cc_NE,0x0b8c36
0b8c2c  bset 0xfd48.0xc
0b8c2e  subb 0xc8c9,0xff1e
0b8c32  movb RL3,#0x0
0b8c34  movb [r12],RL3
0b8c36  LAB_0b8c36: jnb 0xfd48.0xc,0x0b8c40
0b8c3a  movb RL3,[r13+#0xc8b7]
0b8c3e  movb [r12],RL3
0b8c40  LAB_0b8c40: subb RL1,#0x1
0b8c42  cmpb RL1,RL2
0b8c44  jmpr cc_UGT,0x0b8c1c
0b8c46  LAB_0b8c46: movb RL1,#0x40
0b8c4a  orb 0xd0d2,RL1
0b8c4e  LAB_0b8c4e: movb RL1,0xd0d2
0b8c52  jnb r1.0x7,0x0b8c9c
0b8c56  movb RL2,#0x7f
0b8c5a  andb 0xd0d2,RL2
0b8c5e  bclr 0xfd48.0xb
0b8c60  movb RL2,0xc8c8
0b8c64  movb RL1,#0x0
0b8c66  cmpb RL2,#0x0
0b8c68  jmpr cc_ULE,0x0b8c94
0b8c6a  LAB_0b8c6a: mov r12,#0xc8b8
0b8c6e  movbz r13,RL1
0b8c70  add r12,r13
0b8c72  movb RL3,[r12]
0b8c74  cmpb RL3,0xc8e0
0b8c78  jmpr cc_NE,0x0b8c84
0b8c7a  bset 0xfd48.0xb
0b8c7c  movb RL3,#0x0
0b8c7e  movb [r12],RL3
0b8c80  addb 0xc8c8,0xff1e
0b8c84  LAB_0b8c84: jnb 0xfd48.0xb,0x0b8c8e
0b8c88  movb RL3,[r13+#0xc8b9]
0b8c8c  movb [r12],RL3
0b8c8e  LAB_0b8c8e: addb RL1,#0x1
0b8c90  cmpb RL1,RL2
0b8c92  jmpr cc_C,0x0b8c6a
0b8c94  LAB_0b8c94: movb RL1,#0x80
0b8c98  orb 0xd0d2,RL1
0b8c9c  LAB_0b8c9c: movb RL1,0xc8e0
0b8ca0  movbz r12,0xc8c8
0b8ca4  movb [r12+#0xc8b8],RL1
0b8ca8  movbz r12,0xc8c8
0b8cac  cmp r12,#0xf
0b8cb0  jmpr cc_SGE,0x0b8cc0
0b8cb2  subb 0xc8c8,0xff1e
0b8cb6  jmpr cc_UC,0x0b8cc0
0b8cb8  LAB_0b8cb8: movb RL1,#0x31
0b8cbc  movb 0xf435,RL1
0b8cc0  LAB_0b8cc0: cmpb RL6,#0x0
0b8cc2  jmpr cc_EQ,0x0b8ccc
0b8cc4  movb RL1,0xf435
0b8cc8  jmpa cc_EQ,0x0b8ba2
0b8ccc  LAB_0b8ccc: movb RL6,0xf435
0b8cd0  jmpr cc_NE,0x0b8cfa
0b8cd2  movb RL1,#0x80
0b8cd6  orb 0xd0d2,RL1
0b8cda  bset 0xfd02.0x6
0b8cdc  bset 0xfd48.0x9
0b8cde  LAB_0b8cde: jb 0xfd02.0xa,0x0b8cfa
0b8ce2  bset 0xfd02.0xa
0b8ce4  mov r8,0xf42e
0b8ce8  mov 0xf604,r8
0b8cec  jmpr cc_UC,0x0b8cfa
0b8cee  LAB_0b8cee: calls 0x0b8812
0b8cf2  LAB_0b8cf2: movb RL6,#0x12
0b8cf6  movb 0xf435,RL6
0b8cfa  LAB_0b8cfa: mov r6,[r0+]
0b8cfc  mov r8,[r0+]
0b8cfe  rets
*/
