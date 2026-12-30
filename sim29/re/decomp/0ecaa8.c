// inj_isr_cc27_sched @ 0ecaa8  (2482 bytes)

/* vec 0x3B CC27IC (bank 0xFBEA): software-triggered injector state-machine planner & sync-start
   (kicked from crank sync via CC27IC.7); S75 09f0d0 */

void inj_isr_cc27_sched(void)

{
  byte bVar1;
  ushort uVar3;
  ushort uVar4;
  uint uVar5;
  short sVar6;
  undefined2 uVar7;
  ushort uVar8;
  undefined2 uVar9;
  short sVar10;
  undefined1 *puVar11;
  undefined1 *puVar12;
  short in_r3;
  char cVar2;
  
  uVar3 = PSW;
  PSW = uVar3 & 0xfff | 0x7000;
  uVar3 = v_crk_sync_flags;
  if ((uVar3 & 0x200) != 0) {
    uVar3 = v_cam_crk_flags;
    if ((uVar3 & 0x200) != 0) {
      v_inj_prime_mask = 0;
      uVar3 = DAT_00fda2;
      DAT_00fda2 = uVar3 & 0xdfff;
      __atomic(1);
      uVar3 = CCM1;
      CCM1 = uVar3 | 0xf0;
      uVar3 = P2;
      P2 = uVar3 | 0x20;
      uVar3 = CC5IC;
      CC5IC = uVar3 & 0xff7f;
      v_inj_cyl_state = '\x02';
      uVar3 = DAT_00fda2;
      DAT_00fda2 = uVar3 & 0x7fff;
      __atomic(1);
      uVar3 = CCM1;
      CCM1 = uVar3 & 0xf0ff;
      uVar3 = P2;
      P2 = uVar3 | 0x40;
      uVar3 = CC6IC;
      CC6IC = uVar3 & 0xff7f;
      DAT_00f558 = '\x02';
      uVar3 = DAT_00fda4;
      DAT_00fda4 = uVar3 & 0xfffd;
      __atomic(1);
      uVar3 = CCM0;
      CCM0 = uVar3 | 0xf0;
      uVar3 = P2;
      P2 = uVar3 | 2;
      uVar3 = CC1IC;
      CC1IC = uVar3 & 0xff7f;
      DAT_00f559 = '\x02';
      uVar3 = DAT_00fda4;
      DAT_00fda4 = uVar3 & 0xfff7;
      __atomic(1);
      uVar3 = CCM1;
      CCM1 = uVar3 | 0xf;
      uVar3 = P2;
      P2 = uVar3 | 0x10;
      uVar3 = CC4IC;
      CC4IC = uVar3 & 0xff7f;
      DAT_00f55a = '\x02';
      goto LAB_0ecd52;
    }
    if (DAT_00f54b != '\0') {
      if (v_inj_cyl_state == '\n') {
        uVar3 = CCM1;
        CCM1 = uVar3 & 0xff9f | 0xf0;
      }
      if (DAT_00f558 == '\n') {
        uVar3 = CCM1;
        CCM1 = uVar3 & 0xf0ff | 0x600;
      }
      if (DAT_00f559 == '\n') {
        uVar3 = CCM0;
        CCM0 = uVar3 & 0xff9f | 0xf0;
      }
      if (DAT_00f55a == '\n') {
        uVar3 = CCM1;
        CCM1 = uVar3 & 0xfff9 | 0xf;
      }
      goto LAB_0ecd52;
    }
    if (v_inj_cyl_state == '\n') {
      uVar3 = DAT_00fda2;
      if ((uVar3 & 0x800) == 0) {
        puVar11 = (undefined1 *)(DAT_00f555 + 0x3f);
        if (0x48 < puVar11) {
          puVar11 = (undefined1 *)(DAT_00f555 - 9);
        }
        CC5 = puVar11;
      }
      uVar3 = CCM1;
      CCM1 = uVar3 & 0xff9f | 0xf0;
      sVar6 = T0;
      puVar11 = (undefined1 *)(sVar6 + -0x3f);
      if ((short)puVar11 < 0) {
        puVar11 = (undefined1 *)(sVar6 + 9);
      }
      sVar6 = T0;
      sVar10 = CC5;
      puVar12 = (undefined1 *)(sVar6 - sVar10);
      if ((short)puVar12 < 0) {
        puVar12 = puVar12 + 0x48;
      }
      if (puVar12 <= puVar11) {
        puVar11 = (undefined1 *)-(short)puVar11;
        if (puVar11 == (undefined1 *)0x0) {
LAB_0ecb4e:
          uVar3 = CC5IC;
          CC5IC = uVar3 | 0x80;
        }
        else {
          if ((short)puVar11 < 0) {
            puVar11 = puVar11 + 0x48;
          }
          if (-1 < (short)((short)puVar11 - (ushort)DAT_00f556)) {
            uVar3 = v_crk_tooth_per_sh;
            uVar5 = (uint)((short)puVar11 - (ushort)DAT_00f556) * (uint)uVar3;
            if ((0x3ffff < uVar5) ||
               (uVar3 = DAT_00f8d8, uVar3 <= ((ushort)uVar5 >> 2 | (short)(uVar5 >> 0x10) << 0xe)))
            goto LAB_0ecb4e;
          }
        }
      }
    }
    if (DAT_00f558 == '\n') {
      uVar3 = DAT_00fda2;
      if ((uVar3 & 0x800) == 0) {
        puVar11 = (undefined1 *)(DAT_00f555 + 9);
        if (0x48 < puVar11) {
          puVar11 = (undefined1 *)(DAT_00f555 - 0x3f);
        }
        CC6 = puVar11;
      }
      uVar3 = CCM1;
      CCM1 = uVar3 & 0xf0ff | 0x600;
      sVar6 = T0;
      puVar11 = (undefined1 *)(sVar6 + -9);
      if ((short)puVar11 < 0) {
        puVar11 = (undefined1 *)(sVar6 + 0x3f);
      }
      sVar6 = T0;
      sVar10 = CC6;
      puVar12 = (undefined1 *)(sVar6 - sVar10);
      if ((short)puVar12 < 0) {
        puVar12 = puVar12 + 0x48;
      }
      if (puVar12 <= puVar11) {
        puVar11 = (undefined1 *)-(short)puVar11;
        if (puVar11 == (undefined1 *)0x0) {
LAB_0ecbce:
          uVar3 = CC6IC;
          CC6IC = uVar3 | 0x80;
        }
        else {
          if ((short)puVar11 < 0) {
            puVar11 = puVar11 + 0x48;
          }
          if (-1 < (short)((short)puVar11 - (ushort)DAT_00f556)) {
            uVar3 = v_crk_tooth_per_sh;
            uVar5 = (uint)((short)puVar11 - (ushort)DAT_00f556) * (uint)uVar3;
            if ((0x3ffff < uVar5) ||
               (uVar3 = DAT_00f8d8, uVar3 <= ((ushort)uVar5 >> 2 | (short)(uVar5 >> 0x10) << 0xe)))
            goto LAB_0ecbce;
          }
        }
      }
    }
    if (DAT_00f559 == '\n') {
      uVar3 = DAT_00fda2;
      if ((uVar3 & 0x800) == 0) {
        puVar11 = (undefined1 *)(DAT_00f555 + 0x1b);
        if (0x48 < puVar11) {
          puVar11 = (undefined1 *)(DAT_00f555 - 0x2d);
        }
        CC1 = puVar11;
      }
      uVar3 = CCM0;
      CCM0 = uVar3 & 0xff9f | 0xf0;
      sVar6 = T0;
      puVar11 = (undefined1 *)(sVar6 + -0x1b);
      if ((short)puVar11 < 0) {
        puVar11 = (undefined1 *)(sVar6 + 0x2d);
      }
      sVar6 = T0;
      sVar10 = CC1;
      puVar12 = (undefined1 *)(sVar6 - sVar10);
      if ((short)puVar12 < 0) {
        puVar12 = puVar12 + 0x48;
      }
      if (puVar12 <= puVar11) {
        puVar11 = (undefined1 *)-(short)puVar11;
        if (puVar11 == (undefined1 *)0x0) {
LAB_0ecc4e:
          uVar3 = CC1IC;
          CC1IC = uVar3 | 0x80;
        }
        else {
          if ((short)puVar11 < 0) {
            puVar11 = puVar11 + 0x48;
          }
          if (-1 < (short)((short)puVar11 - (ushort)DAT_00f556)) {
            uVar3 = v_crk_tooth_per_sh;
            uVar5 = (uint)((short)puVar11 - (ushort)DAT_00f556) * (uint)uVar3;
            if ((0x3ffff < uVar5) ||
               (uVar3 = DAT_00f8d8, uVar3 <= ((ushort)uVar5 >> 2 | (short)(uVar5 >> 0x10) << 0xe)))
            goto LAB_0ecc4e;
          }
        }
      }
    }
    if (DAT_00f55a == '\n') {
      uVar3 = DAT_00fda2;
      if ((uVar3 & 0x800) == 0) {
        puVar11 = (undefined1 *)(DAT_00f555 + 0x2d);
        if (0x48 < puVar11) {
          puVar11 = (undefined1 *)(DAT_00f555 - 0x1b);
        }
        CC4 = puVar11;
      }
      uVar3 = CCM1;
      CCM1 = uVar3 & 0xfff9 | 0xf;
      sVar6 = T0;
      puVar11 = (undefined1 *)(sVar6 + -0x2d);
      if ((short)puVar11 < 0) {
        puVar11 = (undefined1 *)(sVar6 + 0x1b);
      }
      sVar6 = T0;
      sVar10 = CC4;
      puVar12 = (undefined1 *)(sVar6 - sVar10);
      if ((short)puVar12 < 0) {
        puVar12 = puVar12 + 0x48;
      }
      if (puVar12 <= puVar11) {
        puVar11 = (undefined1 *)-(short)puVar11;
        if (puVar11 != (undefined1 *)0x0) {
          if ((short)puVar11 < 0) {
            puVar11 = puVar11 + 0x48;
          }
          if ((short)((short)puVar11 - (ushort)DAT_00f556) < 0) goto LAB_0ecd52;
          uVar3 = v_crk_tooth_per_sh;
          uVar5 = (uint)((short)puVar11 - (ushort)DAT_00f556) * (uint)uVar3;
          if ((uVar5 < 0x40000) &&
             (uVar3 = DAT_00f8d8, ((ushort)uVar5 >> 2 | (short)(uVar5 >> 0x10) << 0xe) < uVar3))
          goto LAB_0ecd52;
        }
        uVar3 = CC4IC;
        CC4IC = uVar3 | 0x80;
      }
    }
LAB_0ecd52:
    uVar3 = T0;
    sVar6 = T0;
    if (sVar6 == 0x24 || uVar3 < 0x24) {
      CC25 = 9;
    }
    else {
      CC25 = 0x2d;
    }
    uVar3 = T0;
    uVar4 = CC25;
    if (uVar3 < uVar4) {
      return;
    }
    uVar3 = SSCTIC;
    SSCTIC = uVar3 | 0x80;
    return;
  }
  uVar3 = DAT_00fda2;
  if ((uVar3 & 0x400) != 0) {
    uVar3 = DAT_00fda2;
    DAT_00fda2 = uVar3 & 0xfbff;
    uVar7 = v_crk_sync_flags;
    uVar9 = v_crk_sync_flags;
    if (((!(bool)((byte)((byte)((ushort)uVar7 >> 8) & (byte)((ushort)uVar9 >> 8)) >> 7)) ||
        (cVar2 = v_inj_prime_mask, cVar2 == '\0')) || (sVar6 = DAT_00f8d8, sVar6 == 0)) {
      v_inj_prime_mask = 0;
      __atomic(1);
      uVar3 = CCM1;
      CCM1 = uVar3 | 0xf0;
      uVar3 = P2;
      P2 = uVar3 | 0x20;
      uVar3 = CC5IC;
      CC5IC = uVar3 & 0xff7f;
      __atomic(1);
      uVar3 = CCM1;
      CCM1 = uVar3 & 0xf0ff;
      uVar3 = P2;
      P2 = uVar3 | 0x40;
      uVar3 = CC6IC;
      CC6IC = uVar3 & 0xff7f;
      __atomic(1);
      uVar3 = CCM0;
      CCM0 = uVar3 | 0xf0;
      uVar3 = P2;
      P2 = uVar3 | 2;
      uVar3 = CC1IC;
      CC1IC = uVar3 & 0xff7f;
      __atomic(1);
      uVar3 = CCM1;
      CCM1 = uVar3 | 0xf;
      uVar3 = P2;
      P2 = uVar3 | 0x10;
      uVar3 = CC4IC;
      CC4IC = uVar3 & 0xff7f;
      v_inj_cyl_state = 2;
      DAT_00f558 = 2;
      DAT_00f559 = 2;
      DAT_00f55a = 2;
      return;
    }
    uVar4 = (ushort)DAT_00f56b;
    uVar8 = v_cam_crk_flags;
    uVar3 = DAT_00fda2;
    DAT_00fda2 = uVar3 & 0xf7ff | (uVar8 >> 0xf) << 0xb;
    uVar3 = P8;
    uVar3 = (uVar3 & 0x40) >> 6;
    bVar1 = v_inj_prime_mask;
    if ((bVar1 & 1) == 0) {
      v_inj_cyl_state = 0x12;
    }
    else {
      v_inj_cyl_state = 10;
      if (DAT_00f54b == '\0') {
        uVar8 = v_cam_crk_flags;
        if ((uVar8 & 0x8000) == 0) {
          bVar1 = DAT_00f550;
          cVar2 = DAT_00f552;
          if (uVar3 != 0) {
            bVar1 = DAT_00f54f;
            cVar2 = DAT_00f551;
          }
          if ((bVar1 & 1) == 0) {
            if (cVar2 == '\0') {
              puVar11 = (undefined1 *)(ushort)DAT_00f54e;
              if (puVar11 == (undefined1 *)0x0) {
                uVar8 = CC5IC;
                CC5IC = uVar8 | 0x80;
              }
            }
            else {
              puVar11 = (undefined1 *)0xfff;
            }
          }
          else {
            puVar11 = (undefined1 *)(ushort)DAT_00f54d;
            if (puVar11 == (undefined1 *)0x0) {
              uVar8 = CC5IC;
              CC5IC = uVar8 | 0x80;
            }
          }
          puVar11 = puVar11 + uVar4;
          if (0x48 < puVar11) {
            puVar11 = puVar11 + -0x48;
          }
        }
        else {
          puVar11 = (undefined1 *)(DAT_00f555 + 0x3f);
          if ((undefined1 *)0x48 < puVar11) {
            puVar11 = (undefined1 *)(DAT_00f555 - 9);
          }
        }
        CC5 = puVar11;
        uVar8 = CC5;
        if (DAT_00f56b == uVar8) {
          uVar8 = CC5IC;
          CC5IC = uVar8 | 0x80;
        }
      }
      else {
        puVar11 = (undefined1 *)(DAT_00f555 + 0x3f);
        if (0x48 < puVar11) {
          puVar11 = (undefined1 *)(DAT_00f555 - 9);
        }
        CC5 = puVar11;
      }
    }
    bVar1 = v_inj_prime_mask;
    if ((bVar1 & 2) == 0) {
      DAT_00f558 = 0x12;
    }
    else {
      DAT_00f558 = 10;
      if (DAT_00f54b == '\0') {
        uVar8 = v_cam_crk_flags;
        if ((uVar8 & 0x8000) == 0) {
          bVar1 = DAT_00f550;
          cVar2 = DAT_00f552;
          if (uVar3 != 0) {
            bVar1 = DAT_00f54f;
            cVar2 = DAT_00f551;
          }
          if ((bVar1 & 2) == 0) {
            if (cVar2 == '\x01') {
              puVar11 = (undefined1 *)(ushort)DAT_00f54e;
              if (puVar11 == (undefined1 *)0x0) {
                uVar8 = CC6IC;
                CC6IC = uVar8 | 0x80;
              }
            }
            else {
              puVar11 = (undefined1 *)0xfff;
            }
          }
          else {
            puVar11 = (undefined1 *)(ushort)DAT_00f54d;
            if (puVar11 == (undefined1 *)0x0) {
              uVar8 = CC6IC;
              CC6IC = uVar8 | 0x80;
            }
          }
          puVar11 = puVar11 + uVar4;
          if (0x48 < puVar11) {
            puVar11 = puVar11 + -0x48;
          }
        }
        else {
          puVar11 = (undefined1 *)(DAT_00f555 + 9);
          if ((undefined1 *)0x48 < puVar11) {
            puVar11 = (undefined1 *)(DAT_00f555 - 0x3f);
          }
        }
        CC6 = puVar11;
        uVar8 = CC6;
        if (DAT_00f56b == uVar8) {
          uVar8 = CC6IC;
          CC6IC = uVar8 | 0x80;
        }
      }
      else {
        puVar11 = (undefined1 *)(DAT_00f555 + 9);
        if (0x48 < puVar11) {
          puVar11 = (undefined1 *)(DAT_00f555 - 0x3f);
        }
        CC6 = puVar11;
      }
    }
    bVar1 = v_inj_prime_mask;
    if ((bVar1 & 4) == 0) {
      DAT_00f559 = 0x12;
    }
    else {
      DAT_00f559 = 10;
      if (DAT_00f54b == '\0') {
        uVar8 = v_cam_crk_flags;
        if ((uVar8 & 0x8000) == 0) {
          bVar1 = DAT_00f550;
          cVar2 = DAT_00f552;
          if (uVar3 != 0) {
            bVar1 = DAT_00f54f;
            cVar2 = DAT_00f551;
          }
          if ((bVar1 & 4) == 0) {
            if (cVar2 == '\x02') {
              puVar11 = (undefined1 *)(ushort)DAT_00f54e;
              if (puVar11 == (undefined1 *)0x0) {
                uVar8 = CC1IC;
                CC1IC = uVar8 | 0x80;
              }
            }
            else {
              puVar11 = (undefined1 *)0xfff;
            }
          }
          else {
            puVar11 = (undefined1 *)(ushort)DAT_00f54d;
            if (puVar11 == (undefined1 *)0x0) {
              uVar8 = CC1IC;
              CC1IC = uVar8 | 0x80;
            }
          }
          puVar11 = puVar11 + uVar4;
          if (0x48 < puVar11) {
            puVar11 = puVar11 + -0x48;
          }
        }
        else {
          puVar11 = (undefined1 *)(DAT_00f555 + 0x1b);
          if ((undefined1 *)0x48 < puVar11) {
            puVar11 = (undefined1 *)(DAT_00f555 - 0x2d);
          }
        }
        CC1 = puVar11;
        uVar8 = CC1;
        if (DAT_00f56b == uVar8) {
          uVar8 = CC1IC;
          CC1IC = uVar8 | 0x80;
        }
      }
      else {
        puVar11 = (undefined1 *)(DAT_00f555 + 0x1b);
        if (0x48 < puVar11) {
          puVar11 = (undefined1 *)(DAT_00f555 - 0x2d);
        }
        CC1 = puVar11;
      }
    }
    bVar1 = v_inj_prime_mask;
    if ((bVar1 & 8) == 0) {
      DAT_00f55a = 0x12;
      return;
    }
    if (DAT_00f54b != '\0') {
      puVar11 = (undefined1 *)(DAT_00f555 + 0x2d);
      if (0x48 < puVar11) {
        puVar11 = (undefined1 *)(DAT_00f555 - 0x1b);
      }
      CC4 = puVar11;
      DAT_00f55a = 10;
      return;
    }
    uVar8 = v_cam_crk_flags;
    if ((uVar8 & 0x8000) == 0) {
      bVar1 = DAT_00f550;
      cVar2 = DAT_00f552;
      if (uVar3 != 0) {
        bVar1 = DAT_00f54f;
        cVar2 = DAT_00f551;
      }
      if ((bVar1 & 8) == 0) {
        if (cVar2 == '\x03') {
          puVar11 = (undefined1 *)(ushort)DAT_00f54e;
          if (puVar11 == (undefined1 *)0x0) {
            uVar3 = CC4IC;
            CC4IC = uVar3 | 0x80;
          }
        }
        else {
          puVar11 = (undefined1 *)0xfff;
        }
      }
      else {
        puVar11 = (undefined1 *)(ushort)DAT_00f54d;
        if (puVar11 == (undefined1 *)0x0) {
          uVar3 = CC4IC;
          CC4IC = uVar3 | 0x80;
        }
      }
      puVar11 = puVar11 + uVar4;
      if (0x48 < puVar11) {
        puVar11 = puVar11 + -0x48;
      }
    }
    else {
      puVar11 = (undefined1 *)(DAT_00f555 + 0x2d);
      if ((undefined1 *)0x48 < puVar11) {
        puVar11 = (undefined1 *)(DAT_00f555 - 0x1b);
      }
    }
    CC4 = puVar11;
    uVar3 = CC4;
    if (DAT_00f56b != uVar3) {
      DAT_00f55a = 10;
      return;
    }
    uVar3 = CC4IC;
    CC4IC = uVar3 | 0x80;
    DAT_00f55a = 10;
    return;
  }
  if (DAT_00f54b != '\0') {
    return;
  }
  if (v_inj_cyl_state == '\n') {
    uVar9 = v_cam_crk_flags;
    uVar7 = DAT_00fda2;
    if ((bool)((byte)((ushort)uVar9 >> 0xf) ^ ((byte)((ushort)uVar7 >> 8) & 8) >> 3)) {
      puVar11 = (undefined1 *)(DAT_00f555 + 0x3f);
      if (0x48 < puVar11) {
        puVar11 = (undefined1 *)(DAT_00f555 - 9);
      }
      CC5 = puVar11;
      puVar11 = (undefined1 *)(DAT_00f56b - 0x3f);
      if ((short)puVar11 < 0) {
        puVar11 = (undefined1 *)(DAT_00f56b + 9);
      }
      sVar6 = CC5;
      puVar12 = (undefined1 *)((ushort)DAT_00f56b - sVar6);
      if ((short)puVar12 < 0) {
        puVar12 = puVar12 + 0x48;
      }
      if (puVar12 <= puVar11) {
        puVar11 = (undefined1 *)-(short)puVar11;
        if (puVar11 != (undefined1 *)0x0) {
          if ((short)puVar11 < 0) {
            puVar11 = puVar11 + 0x48;
          }
          uVar3 = v_crk_tooth_per_sh;
          uVar5 = ZEXT24(puVar11) * (uint)uVar3;
          if ((uVar5 < 0x40000) &&
             (uVar3 = DAT_00f8d8, ((ushort)uVar5 >> 2 | (short)(uVar5 >> 0x10) << 0xe) < uVar3))
          goto LAB_0ed180;
        }
        uVar3 = CC5IC;
        CC5IC = uVar3 | 0x80;
      }
    }
    else {
      puVar11 = (undefined1 *)((ushort)DAT_00f56b - in_r3);
      if ((short)puVar11 < 0) {
        puVar11 = puVar11 + 0x48;
      }
      sVar6 = CC5;
      puVar12 = (undefined1 *)(sVar6 - in_r3);
      if ((short)puVar12 < 0) {
        puVar12 = puVar12 + 0x48;
      }
      if (puVar12 <= puVar11) {
        uVar3 = CC5IC;
        CC5IC = uVar3 | 0x80;
      }
    }
  }
  else {
    uVar3 = v_cam_crk_flags;
    if (((uVar3 & 0x8000) != 0) &&
       (((v_inj_cyl_state == '\x10' || (v_inj_cyl_state == '\x16')) || (v_inj_cyl_state == '\x12')))
       ) {
      puVar11 = (undefined1 *)((ushort)DAT_00f56b - in_r3);
      if ((short)puVar11 < 0) {
        puVar11 = puVar11 + 0x48;
      }
      puVar12 = (undefined1 *)(-in_r3 + 0x3f);
      if ((short)puVar12 < 0) {
        puVar12 = (undefined1 *)(-in_r3 + 0x87);
      }
      if (puVar12 <= puVar11) {
        uVar3 = DAT_00fda2;
        DAT_00fda2 = uVar3 | 0x2000;
        if ((DAT_00f54c != '\0') && ((v_inj_cyl_state == '\x10' || (v_inj_cyl_state == '\x16')))) {
          uVar3 = CC5IC;
          CC5IC = uVar3 | 0x80;
        }
      }
    }
  }
LAB_0ed180:
  if (DAT_00f558 == '\n') {
    uVar9 = v_cam_crk_flags;
    uVar7 = DAT_00fda2;
    if ((bool)((byte)((ushort)uVar9 >> 0xf) ^ ((byte)((ushort)uVar7 >> 8) & 8) >> 3)) {
      puVar11 = (undefined1 *)(DAT_00f555 + 9);
      if (0x48 < puVar11) {
        puVar11 = (undefined1 *)(DAT_00f555 - 0x3f);
      }
      CC6 = puVar11;
      puVar11 = (undefined1 *)(DAT_00f56b - 9);
      if ((short)puVar11 < 0) {
        puVar11 = (undefined1 *)(DAT_00f56b + 0x3f);
      }
      sVar6 = CC6;
      puVar12 = (undefined1 *)((ushort)DAT_00f56b - sVar6);
      if ((short)puVar12 < 0) {
        puVar12 = puVar12 + 0x48;
      }
      if (puVar12 <= puVar11) {
        puVar11 = (undefined1 *)-(short)puVar11;
        if (puVar11 != (undefined1 *)0x0) {
          if ((short)puVar11 < 0) {
            puVar11 = puVar11 + 0x48;
          }
          uVar3 = v_crk_tooth_per_sh;
          uVar5 = ZEXT24(puVar11) * (uint)uVar3;
          if ((uVar5 < 0x40000) &&
             (uVar3 = DAT_00f8d8, ((ushort)uVar5 >> 2 | (short)(uVar5 >> 0x10) << 0xe) < uVar3))
          goto LAB_0ed26c;
        }
        uVar3 = CC6IC;
        CC6IC = uVar3 | 0x80;
      }
    }
    else {
      puVar11 = (undefined1 *)((ushort)DAT_00f56b - in_r3);
      if ((short)puVar11 < 0) {
        puVar11 = puVar11 + 0x48;
      }
      sVar6 = CC6;
      puVar12 = (undefined1 *)(sVar6 - in_r3);
      if ((short)puVar12 < 0) {
        puVar12 = puVar12 + 0x48;
      }
      if (puVar12 <= puVar11) {
        uVar3 = CC6IC;
        CC6IC = uVar3 | 0x80;
      }
    }
  }
  else {
    uVar3 = v_cam_crk_flags;
    if (((uVar3 & 0x8000) != 0) &&
       (((DAT_00f558 == '\x10' || (DAT_00f558 == '\x16')) || (DAT_00f558 == '\x12')))) {
      puVar11 = (undefined1 *)((ushort)DAT_00f56b - in_r3);
      if ((short)puVar11 < 0) {
        puVar11 = puVar11 + 0x48;
      }
      puVar12 = (undefined1 *)(-in_r3 + 9);
      if ((short)puVar12 < 0) {
        puVar12 = (undefined1 *)(-in_r3 + 0x51);
      }
      if (puVar12 <= puVar11) {
        uVar3 = DAT_00fda2;
        DAT_00fda2 = uVar3 | 0x8000;
        if ((DAT_00f54c != '\0') && ((DAT_00f558 == '\x10' || (DAT_00f558 == '\x16')))) {
          uVar3 = CC6IC;
          CC6IC = uVar3 | 0x80;
        }
      }
    }
  }
LAB_0ed26c:
  if (DAT_00f559 == '\n') {
    uVar9 = v_cam_crk_flags;
    uVar7 = DAT_00fda2;
    if ((bool)((byte)((ushort)uVar9 >> 0xf) ^ ((byte)((ushort)uVar7 >> 8) & 8) >> 3)) {
      puVar11 = (undefined1 *)(DAT_00f555 + 0x1b);
      if (0x48 < puVar11) {
        puVar11 = (undefined1 *)(DAT_00f555 - 0x2d);
      }
      CC1 = puVar11;
      puVar11 = (undefined1 *)(DAT_00f56b - 0x1b);
      if ((short)puVar11 < 0) {
        puVar11 = (undefined1 *)(DAT_00f56b + 0x2d);
      }
      sVar6 = CC1;
      puVar12 = (undefined1 *)((ushort)DAT_00f56b - sVar6);
      if ((short)puVar12 < 0) {
        puVar12 = puVar12 + 0x48;
      }
      if (puVar12 <= puVar11) {
        puVar11 = (undefined1 *)-(short)puVar11;
        if (puVar11 != (undefined1 *)0x0) {
          if ((short)puVar11 < 0) {
            puVar11 = puVar11 + 0x48;
          }
          uVar3 = v_crk_tooth_per_sh;
          uVar5 = ZEXT24(puVar11) * (uint)uVar3;
          if ((uVar5 < 0x40000) &&
             (uVar3 = DAT_00f8d8, ((ushort)uVar5 >> 2 | (short)(uVar5 >> 0x10) << 0xe) < uVar3))
          goto LAB_0ed35a;
        }
        uVar3 = CC1IC;
        CC1IC = uVar3 | 0x80;
      }
    }
    else {
      puVar11 = (undefined1 *)((ushort)DAT_00f56b - in_r3);
      if ((short)puVar11 < 0) {
        puVar11 = puVar11 + 0x48;
      }
      sVar6 = CC1;
      puVar12 = (undefined1 *)(sVar6 - in_r3);
      if ((short)puVar12 < 0) {
        puVar12 = puVar12 + 0x48;
      }
      if (puVar12 <= puVar11) {
        uVar3 = CC1IC;
        CC1IC = uVar3 | 0x80;
      }
    }
  }
  else {
    uVar3 = v_cam_crk_flags;
    if (((uVar3 & 0x8000) != 0) &&
       (((DAT_00f559 == '\x10' || (DAT_00f559 == '\x16')) || (DAT_00f559 == '\x12')))) {
      puVar11 = (undefined1 *)((ushort)DAT_00f56b - in_r3);
      if ((short)puVar11 < 0) {
        puVar11 = puVar11 + 0x48;
      }
      puVar12 = (undefined1 *)(-in_r3 + 0x1b);
      if ((short)puVar12 < 0) {
        puVar12 = (undefined1 *)(-in_r3 + 99);
      }
      if (puVar12 <= puVar11) {
        uVar3 = DAT_00fda4;
        DAT_00fda4 = uVar3 | 2;
        if ((DAT_00f54c != '\0') && ((DAT_00f559 == '\x10' || (DAT_00f559 == '\x16')))) {
          uVar3 = CC1IC;
          CC1IC = uVar3 | 0x80;
        }
      }
    }
  }
LAB_0ed35a:
  if (DAT_00f55a == '\n') {
    uVar9 = v_cam_crk_flags;
    uVar7 = DAT_00fda2;
    if ((bool)((byte)((ushort)uVar9 >> 0xf) ^ ((byte)((ushort)uVar7 >> 8) & 8) >> 3)) {
      puVar11 = (undefined1 *)(DAT_00f555 + 0x2d);
      if (0x48 < puVar11) {
        puVar11 = (undefined1 *)(DAT_00f555 - 0x1b);
      }
      CC4 = puVar11;
      puVar11 = (undefined1 *)(DAT_00f56b - 0x2d);
      if ((short)puVar11 < 0) {
        puVar11 = (undefined1 *)(DAT_00f56b + 0x1b);
      }
      sVar6 = CC4;
      puVar12 = (undefined1 *)((ushort)DAT_00f56b - sVar6);
      if ((short)puVar12 < 0) {
        puVar12 = puVar12 + 0x48;
      }
      if (puVar12 <= puVar11) {
        puVar11 = (undefined1 *)-(short)puVar11;
        if (puVar11 != (undefined1 *)0x0) {
          if ((short)puVar11 < 0) {
            puVar11 = puVar11 + 0x48;
          }
          uVar3 = v_crk_tooth_per_sh;
          uVar5 = ZEXT24(puVar11) * (uint)uVar3;
          if ((uVar5 < 0x40000) &&
             (uVar3 = DAT_00f8d8, ((ushort)uVar5 >> 2 | (short)(uVar5 >> 0x10) << 0xe) < uVar3))
          goto LAB_0ed448;
        }
        uVar3 = CC4IC;
        CC4IC = uVar3 | 0x80;
      }
    }
    else {
      puVar11 = (undefined1 *)((ushort)DAT_00f56b - in_r3);
      if ((short)puVar11 < 0) {
        puVar11 = puVar11 + 0x48;
      }
      sVar6 = CC4;
      puVar12 = (undefined1 *)(sVar6 - in_r3);
      if ((short)puVar12 < 0) {
        puVar12 = puVar12 + 0x48;
      }
      if (puVar12 <= puVar11) {
        uVar3 = CC4IC;
        CC4IC = uVar3 | 0x80;
      }
    }
  }
  else {
    uVar3 = v_cam_crk_flags;
    if (((uVar3 & 0x8000) != 0) &&
       (((DAT_00f55a == '\x10' || (DAT_00f55a == '\x16')) || (DAT_00f55a == '\x12')))) {
      puVar11 = (undefined1 *)((ushort)DAT_00f56b - in_r3);
      if ((short)puVar11 < 0) {
        puVar11 = puVar11 + 0x48;
      }
      puVar12 = (undefined1 *)(-in_r3 + 0x2d);
      if ((short)puVar12 < 0) {
        puVar12 = (undefined1 *)(-in_r3 + 0x75);
      }
      if (puVar12 <= puVar11) {
        uVar3 = DAT_00fda4;
        DAT_00fda4 = uVar3 | 8;
        if ((DAT_00f54c != '\0') && ((DAT_00f55a == '\x10' || (DAT_00f55a == '\x16')))) {
          uVar3 = CC4IC;
          CC4IC = uVar3 | 0x80;
        }
      }
    }
  }
LAB_0ed448:
  uVar7 = DAT_00fda2;
  uVar4 = v_cam_crk_flags;
  uVar3 = DAT_00fda2;
  DAT_00fda2 = uVar3 & 0xf7ff | (uVar4 >> 0xf) << 0xb;
  return;
}


/* ---- disassembly ----
0ecaa8  scxt 0xfe10,#0xfbea
0ecaac  bfldh 0xff10,#0xf0,#0x70
0ecab0  scxt 0xff0e,#0x0
0ecab4  push 0xfe0c
0ecab6  push 0xfe0e
0ecab8  jb 0xfdd4.0x9,0x0ecac0
0ecabc  jmpa cc_UC,0x0ecd7e
0ecac0  LAB_0ecac0: jnb 0xfda6.0x9,0x0ecac8
0ecac4  jmpa cc_UC,0x0eccfe
0ecac8  LAB_0ecac8: movb RL2,0xf54b
0ecacc  jmpa cc_NE,0x0eccd2
0ecad0  movb RL2,#0xa
0ecad2  cmpb RL2,0xf557
0ecad6  jmpr cc_NE,0x0ecb50
0ecad8  jb 0xfda2.0xb,0x0ecaf2
0ecadc  movbz r0,0xf555
0ecae0  add r0,#0x3f
0ecae4  cmp r0,#0x48
0ecae8  jmpr cc_ULE,0x0ecaee
0ecaea  sub r0,#0x48
0ecaee  LAB_0ecaee: mov 0xfe8a,r0
0ecaf2  LAB_0ecaf2: bfldl 0xff54,#0x60,#0xf0
0ecaf6  mov r0,0xfe50
0ecafa  sub r0,#0x3f
0ecafe  cmp r0,#0x0
0ecb00  jmpr cc_SGE,0x0ecb06
0ecb02  add r0,#0x48
0ecb06  LAB_0ecb06: mov r1,0xfe50
0ecb0a  sub r1,0xfe8a
0ecb0e  cmp r1,#0x0
0ecb10  jmpr cc_SGE,0x0ecb16
0ecb12  add r1,#0x48
0ecb16  LAB_0ecb16: cmp r0,r1
0ecb18  jmpr cc_C,0x0ecb50
0ecb1a  neg r0
0ecb1c  jmpr cc_EQ,0x0ecb4e
0ecb1e  cmp r0,#0x0
0ecb20  jmpr cc_SGE,0x0ecb26
0ecb22  add r0,#0x48
0ecb26  LAB_0ecb26: movbz r1,0xf556
0ecb2a  sub r0,r1
0ecb2c  jmpr cc_N,0x0ecb50
0ecb2e  mov r1,0xf984
0ecb32  mulu r0,r1
0ecb34  cmp 0xfe0c,#0x3
0ecb38  jmpr cc_UGT,0x0ecb4e
0ecb3a  mov r0,0xfe0e
0ecb3e  mov r1,0xfe0c
0ecb42  shl r1,#0xe
0ecb44  shr r0,#0x2
0ecb46  or r0,r1
0ecb48  cmp r0,0xf8d8
0ecb4c  jmpr cc_C,0x0ecb50
0ecb4e  LAB_0ecb4e: bset 0xff82.0x7
0ecb50  LAB_0ecb50: movb RL2,#0xa
0ecb52  cmpb RL2,0xf558
0ecb56  jmpr cc_NE,0x0ecbd0
0ecb58  jb 0xfda2.0xb,0x0ecb72
0ecb5c  movbz r0,0xf555
0ecb60  add r0,#0x9
0ecb64  cmp r0,#0x48
0ecb68  jmpr cc_ULE,0x0ecb6e
0ecb6a  sub r0,#0x48
0ecb6e  LAB_0ecb6e: mov 0xfe8c,r0
0ecb72  LAB_0ecb72: bfldh 0xff54,#0xf,#0x6
0ecb76  mov r0,0xfe50
0ecb7a  sub r0,#0x9
0ecb7e  cmp r0,#0x0
0ecb80  jmpr cc_SGE,0x0ecb86
0ecb82  add r0,#0x48
0ecb86  LAB_0ecb86: mov r1,0xfe50
0ecb8a  sub r1,0xfe8c
0ecb8e  cmp r1,#0x0
0ecb90  jmpr cc_SGE,0x0ecb96
0ecb92  add r1,#0x48
0ecb96  LAB_0ecb96: cmp r0,r1
0ecb98  jmpr cc_C,0x0ecbd0
0ecb9a  neg r0
0ecb9c  jmpr cc_EQ,0x0ecbce
0ecb9e  cmp r0,#0x0
0ecba0  jmpr cc_SGE,0x0ecba6
0ecba2  add r0,#0x48
0ecba6  LAB_0ecba6: movbz r1,0xf556
0ecbaa  sub r0,r1
0ecbac  jmpr cc_N,0x0ecbd0
0ecbae  mov r1,0xf984
0ecbb2  mulu r0,r1
0ecbb4  cmp 0xfe0c,#0x3
0ecbb8  jmpr cc_UGT,0x0ecbce
0ecbba  mov r0,0xfe0e
0ecbbe  mov r1,0xfe0c
0ecbc2  shl r1,#0xe
0ecbc4  shr r0,#0x2
0ecbc6  or r0,r1
0ecbc8  cmp r0,0xf8d8
0ecbcc  jmpr cc_C,0x0ecbd0
0ecbce  LAB_0ecbce: bset 0xff84.0x7
0ecbd0  LAB_0ecbd0: movb RL2,#0xa
0ecbd2  cmpb RL2,0xf559
0ecbd6  jmpr cc_NE,0x0ecc50
0ecbd8  jb 0xfda2.0xb,0x0ecbf2
0ecbdc  movbz r0,0xf555
0ecbe0  add r0,#0x1b
0ecbe4  cmp r0,#0x48
0ecbe8  jmpr cc_ULE,0x0ecbee
0ecbea  sub r0,#0x48
0ecbee  LAB_0ecbee: mov 0xfe82,r0
0ecbf2  LAB_0ecbf2: bfldl 0xff52,#0x60,#0xf0
0ecbf6  mov r0,0xfe50
0ecbfa  sub r0,#0x1b
0ecbfe  cmp r0,#0x0
0ecc00  jmpr cc_SGE,0x0ecc06
0ecc02  add r0,#0x48
0ecc06  LAB_0ecc06: mov r1,0xfe50
0ecc0a  sub r1,0xfe82
0ecc0e  cmp r1,#0x0
0ecc10  jmpr cc_SGE,0x0ecc16
0ecc12  add r1,#0x48
0ecc16  LAB_0ecc16: cmp r0,r1
0ecc18  jmpr cc_C,0x0ecc50
0ecc1a  neg r0
0ecc1c  jmpr cc_EQ,0x0ecc4e
0ecc1e  cmp r0,#0x0
0ecc20  jmpr cc_SGE,0x0ecc26
0ecc22  add r0,#0x48
0ecc26  LAB_0ecc26: movbz r1,0xf556
0ecc2a  sub r0,r1
0ecc2c  jmpr cc_N,0x0ecc50
0ecc2e  mov r1,0xf984
0ecc32  mulu r0,r1
0ecc34  cmp 0xfe0c,#0x3
0ecc38  jmpr cc_UGT,0x0ecc4e
0ecc3a  mov r0,0xfe0e
0ecc3e  mov r1,0xfe0c
0ecc42  shl r1,#0xe
0ecc44  shr r0,#0x2
0ecc46  or r0,r1
0ecc48  cmp r0,0xf8d8
0ecc4c  jmpr cc_C,0x0ecc50
0ecc4e  LAB_0ecc4e: bset 0xff7a.0x7
0ecc50  LAB_0ecc50: movb RL2,#0xa
0ecc52  cmpb RL2,0xf55a
0ecc56  jmpr cc_NE,0x0eccd0
0ecc58  jb 0xfda2.0xb,0x0ecc72
0ecc5c  movbz r0,0xf555
0ecc60  add r0,#0x2d
0ecc64  cmp r0,#0x48
0ecc68  jmpr cc_ULE,0x0ecc6e
0ecc6a  sub r0,#0x48
0ecc6e  LAB_0ecc6e: mov 0xfe88,r0
0ecc72  LAB_0ecc72: bfldl 0xff54,#0x6,#0xf
0ecc76  mov r0,0xfe50
0ecc7a  sub r0,#0x2d
0ecc7e  cmp r0,#0x0
0ecc80  jmpr cc_SGE,0x0ecc86
0ecc82  add r0,#0x48
0ecc86  LAB_0ecc86: mov r1,0xfe50
0ecc8a  sub r1,0xfe88
0ecc8e  cmp r1,#0x0
0ecc90  jmpr cc_SGE,0x0ecc96
0ecc92  add r1,#0x48
0ecc96  LAB_0ecc96: cmp r0,r1
0ecc98  jmpr cc_C,0x0eccd0
0ecc9a  neg r0
0ecc9c  jmpr cc_EQ,0x0eccce
0ecc9e  cmp r0,#0x0
0ecca0  jmpr cc_SGE,0x0ecca6
0ecca2  add r0,#0x48
0ecca6  LAB_0ecca6: movbz r1,0xf556
0eccaa  sub r0,r1
0eccac  jmpr cc_N,0x0eccd0
0eccae  mov r1,0xf984
0eccb2  mulu r0,r1
0eccb4  cmp 0xfe0c,#0x3
0eccb8  jmpr cc_UGT,0x0eccce
0eccba  mov r0,0xfe0e
0eccbe  mov r1,0xfe0c
0eccc2  shl r1,#0xe
0eccc4  shr r0,#0x2
0eccc6  or r0,r1
0eccc8  cmp r0,0xf8d8
0ecccc  jmpr cc_C,0x0eccd0
0eccce  LAB_0eccce: bset 0xff80.0x7
0eccd0  LAB_0eccd0: jmpr cc_UC,0x0ecd52
0eccd2  LAB_0eccd2: movb RL2,#0xa
0eccd4  cmpb RL2,0xf557
0eccd8  jmpr cc_NE,0x0eccde
0eccda  bfldl 0xff54,#0x60,#0xf0
0eccde  LAB_0eccde: cmpb RL2,0xf558
0ecce2  jmpr cc_NE,0x0ecce8
0ecce4  bfldh 0xff54,#0xf,#0x6
0ecce8  LAB_0ecce8: cmpb RL2,0xf559
0eccec  jmpr cc_NE,0x0eccf2
0eccee  bfldl 0xff52,#0x60,#0xf0
0eccf2  LAB_0eccf2: cmpb RL2,0xf55a
0eccf6  jmpr cc_NE,0x0eccfc
0eccf8  bfldl 0xff54,#0x6,#0xf
0eccfc  LAB_0eccfc: jmpr cc_UC,0x0ecd52
0eccfe  LAB_0eccfe: movb 0xe7dc,0xff1c
0ecd02  bclr 0xfda2.0xd
0ecd04  mov r4,#0x0
0ecd06  atomic #0x1
0ecd08  bfldl 0xff54,#0x0,#0xf0
0ecd0c  bset 0xffc0.0x5
0ecd0e  bclr 0xff82.0x7
0ecd10  movb RL2,#0x2
0ecd12  movb 0xf557,RL2
0ecd16  bclr 0xfda2.0xf
0ecd18  mov r5,#0x0
0ecd1a  atomic #0x1
0ecd1c  bfldh 0xff54,#0xf,#0x0
0ecd20  bset 0xffc0.0x6
0ecd22  bclr 0xff84.0x7
0ecd24  movb RL2,#0x2
0ecd26  movb 0xf558,RL2
0ecd2a  bclr 0xfda4.0x1
0ecd2c  mov r6,#0x0
0ecd2e  atomic #0x1
0ecd30  bfldl 0xff52,#0x0,#0xf0
0ecd34  bset 0xffc0.0x1
0ecd36  bclr 0xff7a.0x7
0ecd38  movb RL2,#0x2
0ecd3a  movb 0xf559,RL2
0ecd3e  bclr 0xfda4.0x3
0ecd40  mov r7,#0x0
0ecd42  atomic #0x1
0ecd44  bfldl 0xff54,#0x0,#0xf
0ecd48  bset 0xffc0.0x4
0ecd4a  bclr 0xff80.0x7
0ecd4c  movb RL2,#0x2
0ecd4e  movb 0xf55a,RL2
0ecd52  LAB_0ecd52: extr #0x1
0ecd54  cmp 0xfe50,#0x24
0ecd58  jmpr cc_UGT,0x0ecd64
0ecd5a  mov 0xfe72,#0x9
0ecd5e  mov r3,#0xc314
0ecd62  jmpr cc_UC,0x0ecd6c
0ecd64  LAB_0ecd64: mov 0xfe72,#0x2d
0ecd68  mov r3,#0xc458
0ecd6c  LAB_0ecd6c: extr #0x1
0ecd6e  cmp 0xfe50,0xfe72
0ecd72  jmpa cc_C,0x0ed450
0ecd76  extr #0x1
0ecd78  bset 0xff72.0x7
0ecd7a  jmpa cc_UC,0x0ed450
0ecd7e  LAB_0ecd7e: jbc 0xfda2.0xa,0x0ecd86
0ecd82  jmpa cc_UC,0x0ed08a
0ecd86  LAB_0ecd86: bcmp 0xfdd4.0xf,0xfdd4.0xf
0ecd8a  jmpa cc_NC,0x0ed03a
0ecd8e  cmpb 0xff1c,0xe7dc
0ecd92  jmpa cc_EQ,0x0ed03a
0ecd96  cmp 0xff1c,0xf8d8
0ecd9a  jmpa cc_EQ,0x0ed03a
0ecd9e  movbz r3,0xf56b
0ecda2  bmov 0xfda2.0xb,0xfda6.0xf
0ecda6  bmov r2.0x0,0xffd4.0x6
0ecdaa  movbz r0,0xe7dc
0ecdae  and r0,#0x1
0ecdb0  jmpr cc_EQ,0x0ece44
0ecdb2  movb RL1,#0xa
0ecdb4  movb 0xf557,RL1
0ecdb8  mov r4,#0x0
0ecdba  movb RL1,0xf54b
0ecdbe  jmpr cc_NE,0x0ece2c
0ecdc0  jb 0xfda6.0xf,0x0ece08
0ecdc4  jb r2.0x0,0x0ecdd2
0ecdc8  movbz r0,0xf550
0ecdcc  movbz r1,0xf552
0ecdd0  jmpr cc_UC,0x0ecdda
0ecdd2  LAB_0ecdd2: movbz r0,0xf54f
0ecdd6  movbz r1,0xf551
0ecdda  LAB_0ecdda: and r0,#0x1
0ecddc  jmpr cc_NE,0x0ecdf2
0ecdde  cmp r1,#0x0
0ecde0  jmpr cc_EQ,0x0ecde8
0ecde2  mov r0,#0xfff
0ecde6  jmpr cc_UC,0x0ecdfa
0ecde8  LAB_0ecde8: movbz r0,0xf54e
0ecdec  jmpr cc_NE,0x0ecdfa
0ecdee  bset 0xff82.0x7
0ecdf0  jmpr cc_UC,0x0ecdfa
0ecdf2  LAB_0ecdf2: movbz r0,0xf54d
0ecdf6  jmpr cc_NE,0x0ecdfa
0ecdf8  bset 0xff82.0x7
0ecdfa  LAB_0ecdfa: add r0,r3
0ecdfc  cmp r0,#0x48
0ece00  jmpr cc_ULE,0x0ece06
0ece02  sub r0,#0x48
0ece06  LAB_0ece06: jmpr cc_UC,0x0ece1a
0ece08  LAB_0ece08: movbz r0,0xf555
0ece0c  add r0,#0x3f
0ece10  cmp r0,#0x48
0ece14  jmpr cc_ULE,0x0ece1a
0ece16  sub r0,#0x48
0ece1a  LAB_0ece1a: mov 0xfe8a,r0
0ece1e  movbz r0,0xf56b
0ece22  cmp r0,0xfe8a
0ece26  jmpr cc_NE,0x0ece4c
0ece28  bset 0xff82.0x7
0ece2a  jmpr cc_UC,0x0ece4c
0ece2c  LAB_0ece2c: movbz r0,0xf555
0ece30  add r0,#0x3f
0ece34  cmp r0,#0x48
0ece38  jmpr cc_ULE,0x0ece3e
0ece3a  sub r0,#0x48
0ece3e  LAB_0ece3e: mov 0xfe8a,r0
0ece42  jmpr cc_UC,0x0ece4c
0ece44  LAB_0ece44: movb RL1,#0x12
0ece48  movb 0xf557,RL1
0ece4c  LAB_0ece4c: movbz r0,0xe7dc
0ece50  and r0,#0x2
0ece52  jmpr cc_EQ,0x0ecee6
0ece54  movb RL1,#0xa
0ece56  movb 0xf558,RL1
0ece5a  mov r5,#0x0
0ece5c  movb RL1,0xf54b
0ece60  jmpr cc_NE,0x0ecece
0ece62  jb 0xfda6.0xf,0x0eceaa
0ece66  jb r2.0x0,0x0ece74
0ece6a  movbz r0,0xf550
0ece6e  movbz r1,0xf552
0ece72  jmpr cc_UC,0x0ece7c
0ece74  LAB_0ece74: movbz r0,0xf54f
0ece78  movbz r1,0xf551
0ece7c  LAB_0ece7c: and r0,#0x2
0ece7e  jmpr cc_NE,0x0ece94
0ece80  cmp r1,#0x1
0ece82  jmpr cc_EQ,0x0ece8a
0ece84  mov r0,#0xfff
0ece88  jmpr cc_UC,0x0ece9c
0ece8a  LAB_0ece8a: movbz r0,0xf54e
0ece8e  jmpr cc_NE,0x0ece9c
0ece90  bset 0xff84.0x7
0ece92  jmpr cc_UC,0x0ece9c
0ece94  LAB_0ece94: movbz r0,0xf54d
0ece98  jmpr cc_NE,0x0ece9c
0ece9a  bset 0xff84.0x7
0ece9c  LAB_0ece9c: add r0,r3
0ece9e  cmp r0,#0x48
0ecea2  jmpr cc_ULE,0x0ecea8
0ecea4  sub r0,#0x48
0ecea8  LAB_0ecea8: jmpr cc_UC,0x0ecebc
0eceaa  LAB_0eceaa: movbz r0,0xf555
0eceae  add r0,#0x9
0eceb2  cmp r0,#0x48
0eceb6  jmpr cc_ULE,0x0ecebc
0eceb8  sub r0,#0x48
0ecebc  LAB_0ecebc: mov 0xfe8c,r0
0ecec0  movbz r0,0xf56b
0ecec4  cmp r0,0xfe8c
0ecec8  jmpr cc_NE,0x0eceee
0ececa  bset 0xff84.0x7
0ececc  jmpr cc_UC,0x0eceee
0ecece  LAB_0ecece: movbz r0,0xf555
0eced2  add r0,#0x9
0eced6  cmp r0,#0x48
0eceda  jmpr cc_ULE,0x0ecee0
0ecedc  sub r0,#0x48
0ecee0  LAB_0ecee0: mov 0xfe8c,r0
0ecee4  jmpr cc_UC,0x0eceee
0ecee6  LAB_0ecee6: movb RL1,#0x12
0eceea  movb 0xf558,RL1
0eceee  LAB_0eceee: movbz r0,0xe7dc
0ecef2  and r0,#0x4
0ecef4  jmpr cc_EQ,0x0ecf88
0ecef6  movb RL1,#0xa
0ecef8  movb 0xf559,RL1
0ecefc  mov r6,#0x0
0ecefe  movb RL1,0xf54b
0ecf02  jmpr cc_NE,0x0ecf70
0ecf04  jb 0xfda6.0xf,0x0ecf4c
0ecf08  jb r2.0x0,0x0ecf16
0ecf0c  movbz r0,0xf550
0ecf10  movbz r1,0xf552
0ecf14  jmpr cc_UC,0x0ecf1e
0ecf16  LAB_0ecf16: movbz r0,0xf54f
0ecf1a  movbz r1,0xf551
0ecf1e  LAB_0ecf1e: and r0,#0x4
0ecf20  jmpr cc_NE,0x0ecf36
0ecf22  cmp r1,#0x2
0ecf24  jmpr cc_EQ,0x0ecf2c
0ecf26  mov r0,#0xfff
0ecf2a  jmpr cc_UC,0x0ecf3e
0ecf2c  LAB_0ecf2c: movbz r0,0xf54e
0ecf30  jmpr cc_NE,0x0ecf3e
0ecf32  bset 0xff7a.0x7
0ecf34  jmpr cc_UC,0x0ecf3e
0ecf36  LAB_0ecf36: movbz r0,0xf54d
0ecf3a  jmpr cc_NE,0x0ecf3e
0ecf3c  bset 0xff7a.0x7
0ecf3e  LAB_0ecf3e: add r0,r3
0ecf40  cmp r0,#0x48
0ecf44  jmpr cc_ULE,0x0ecf4a
0ecf46  sub r0,#0x48
0ecf4a  LAB_0ecf4a: jmpr cc_UC,0x0ecf5e
0ecf4c  LAB_0ecf4c: movbz r0,0xf555
0ecf50  add r0,#0x1b
0ecf54  cmp r0,#0x48
0ecf58  jmpr cc_ULE,0x0ecf5e
0ecf5a  sub r0,#0x48
0ecf5e  LAB_0ecf5e: mov 0xfe82,r0
0ecf62  movbz r0,0xf56b
0ecf66  cmp r0,0xfe82
0ecf6a  jmpr cc_NE,0x0ecf90
0ecf6c  bset 0xff7a.0x7
0ecf6e  jmpr cc_UC,0x0ecf90
0ecf70  LAB_0ecf70: movbz r0,0xf555
0ecf74  add r0,#0x1b
0ecf78  cmp r0,#0x48
0ecf7c  jmpr cc_ULE,0x0ecf82
0ecf7e  sub r0,#0x48
0ecf82  LAB_0ecf82: mov 0xfe82,r0
0ecf86  jmpr cc_UC,0x0ecf90
0ecf88  LAB_0ecf88: movb RL1,#0x12
0ecf8c  movb 0xf559,RL1
0ecf90  LAB_0ecf90: movbz r0,0xe7dc
0ecf94  and r0,#0x8
0ecf98  jmpr cc_EQ,0x0ed02e
0ecf9a  movb RL1,#0xa
0ecf9c  movb 0xf55a,RL1
0ecfa0  mov r7,#0x0
0ecfa2  movb RL1,0xf54b
0ecfa6  jmpr cc_NE,0x0ed016
0ecfa8  jb 0xfda6.0xf,0x0ecff2
0ecfac  jb r2.0x0,0x0ecfba
0ecfb0  movbz r0,0xf550
0ecfb4  movbz r1,0xf552
0ecfb8  jmpr cc_UC,0x0ecfc2
0ecfba  LAB_0ecfba: movbz r0,0xf54f
0ecfbe  movbz r1,0xf551
0ecfc2  LAB_0ecfc2: and r0,#0x8
0ecfc6  jmpr cc_NE,0x0ecfdc
0ecfc8  cmp r1,#0x3
0ecfca  jmpr cc_EQ,0x0ecfd2
0ecfcc  mov r0,#0xfff
0ecfd0  jmpr cc_UC,0x0ecfe4
0ecfd2  LAB_0ecfd2: movbz r0,0xf54e
0ecfd6  jmpr cc_NE,0x0ecfe4
0ecfd8  bset 0xff80.0x7
0ecfda  jmpr cc_UC,0x0ecfe4
0ecfdc  LAB_0ecfdc: movbz r0,0xf54d
0ecfe0  jmpr cc_NE,0x0ecfe4
0ecfe2  bset 0xff80.0x7
0ecfe4  LAB_0ecfe4: add r0,r3
0ecfe6  cmp r0,#0x48
0ecfea  jmpr cc_ULE,0x0ecff0
0ecfec  sub r0,#0x48
0ecff0  LAB_0ecff0: jmpr cc_UC,0x0ed004
0ecff2  LAB_0ecff2: movbz r0,0xf555
0ecff6  add r0,#0x2d
0ecffa  cmp r0,#0x48
0ecffe  jmpr cc_ULE,0x0ed004
0ed000  sub r0,#0x48
0ed004  LAB_0ed004: mov 0xfe88,r0
0ed008  movbz r0,0xf56b
0ed00c  cmp r0,0xfe88
0ed010  jmpr cc_NE,0x0ed036
0ed012  bset 0xff80.0x7
0ed014  jmpr cc_UC,0x0ed036
0ed016  LAB_0ed016: movbz r0,0xf555
0ed01a  add r0,#0x2d
0ed01e  cmp r0,#0x48
0ed022  jmpr cc_ULE,0x0ed028
0ed024  sub r0,#0x48
0ed028  LAB_0ed028: mov 0xfe88,r0
0ed02c  jmpr cc_UC,0x0ed036
0ed02e  LAB_0ed02e: movb RL1,#0x12
0ed032  movb 0xf55a,RL1
0ed036  LAB_0ed036: jmpa cc_UC,0x0ed450
0ed03a  LAB_0ed03a: movb 0xe7dc,0xff1c
0ed03e  mov r4,#0x0
0ed040  atomic #0x1
0ed042  bfldl 0xff54,#0x0,#0xf0
0ed046  bset 0xffc0.0x5
0ed048  bclr 0xff82.0x7
0ed04a  movb RL2,#0x2
0ed04c  movb 0xf557,RL2
0ed050  mov r5,#0x0
0ed052  atomic #0x1
0ed054  bfldh 0xff54,#0xf,#0x0
0ed058  bset 0xffc0.0x6
0ed05a  bclr 0xff84.0x7
0ed05c  movb RL2,#0x2
0ed05e  movb 0xf558,RL2
0ed062  mov r6,#0x0
0ed064  atomic #0x1
0ed066  bfldl 0xff52,#0x0,#0xf0
0ed06a  bset 0xffc0.0x1
0ed06c  bclr 0xff7a.0x7
0ed06e  movb RL2,#0x2
0ed070  movb 0xf559,RL2
0ed074  mov r7,#0x0
0ed076  atomic #0x1
0ed078  bfldl 0xff54,#0x0,#0xf
0ed07c  bset 0xffc0.0x4
0ed07e  bclr 0xff80.0x7
0ed080  movb RL2,#0x2
0ed082  movb 0xf55a,RL2
0ed086  jmpa cc_UC,0x0ed450
0ed08a  LAB_0ed08a: movb RL2,0xf54b
0ed08e  jmpa cc_NE,0x0ed450
0ed092  movb RL2,0xf557
0ed096  cmpb RL2,#0xa
0ed09a  jmpr cc_NE,0x0ed130
0ed09c  bcmp 0xfda6.0xf,0xfda2.0xb
0ed0a0  jmpr cc_NN,0x0ed10c
0ed0a2  movbz r0,0xf555
0ed0a6  add r0,#0x3f
0ed0aa  cmp r0,#0x48
0ed0ae  jmpr cc_ULE,0x0ed0b4
0ed0b0  sub r0,#0x48
0ed0b4  LAB_0ed0b4: mov 0xfe8a,r0
0ed0b8  movbz r0,0xf56b
0ed0bc  sub r0,#0x3f
0ed0c0  cmp r0,#0x0
0ed0c2  jmpr cc_SGE,0x0ed0c8
0ed0c4  add r0,#0x48
0ed0c8  LAB_0ed0c8: movbz r1,0xf56b
0ed0cc  sub r1,0xfe8a
0ed0d0  cmp r1,#0x0
0ed0d2  jmpr cc_SGE,0x0ed0d8
0ed0d4  add r1,#0x48
0ed0d8  LAB_0ed0d8: cmp r0,r1
0ed0da  jmpr cc_C,0x0ed180
0ed0dc  neg r0
0ed0de  jmpr cc_EQ,0x0ed108
0ed0e0  cmp r0,#0x0
0ed0e2  jmpr cc_SGE,0x0ed0e8
0ed0e4  add r0,#0x48
0ed0e8  LAB_0ed0e8: mov r1,0xf984
0ed0ec  mulu r0,r1
0ed0ee  cmp 0xfe0c,#0x3
0ed0f2  jmpr cc_UGT,0x0ed108
0ed0f4  mov r0,0xfe0e
0ed0f8  mov r1,0xfe0c
0ed0fc  shl r1,#0xe
0ed0fe  shr r0,#0x2
0ed100  or r0,r1
0ed102  cmp r0,0xf8d8
0ed106  jmpr cc_C,0x0ed180
0ed108  LAB_0ed108: bset 0xff82.0x7
0ed10a  jmpr cc_UC,0x0ed180
0ed10c  LAB_0ed10c: movbz r0,0xf56b
0ed110  sub r0,r3
0ed112  cmp r0,#0x0
0ed114  jmpr cc_SGE,0x0ed11a
0ed116  add r0,#0x48
0ed11a  LAB_0ed11a: mov r1,0xfe8a
0ed11e  sub r1,r3
0ed120  cmp r1,#0x0
0ed122  jmpr cc_SGE,0x0ed128
0ed124  add r1,#0x48
0ed128  LAB_0ed128: cmp r0,r1
0ed12a  jmpr cc_C,0x0ed180
0ed12c  bset 0xff82.0x7
0ed12e  jmpr cc_UC,0x0ed180
0ed130  LAB_0ed130: jnb 0xfda6.0xf,0x0ed180
0ed134  cmpb RL2,#0x10
0ed138  jmpr cc_EQ,0x0ed146
0ed13a  cmpb RL2,#0x16
0ed13e  jmpr cc_EQ,0x0ed146
0ed140  cmpb RL2,#0x12
0ed144  jmpr cc_NE,0x0ed180
0ed146  LAB_0ed146: movbz r0,0xf56b
0ed14a  sub r0,r3
0ed14c  cmp r0,#0x0
0ed14e  jmpr cc_SGE,0x0ed154
0ed150  add r0,#0x48
0ed154  LAB_0ed154: mov r1,#0x3f
0ed158  sub r1,r3
0ed15a  cmp r1,#0x0
0ed15c  jmpr cc_SGE,0x0ed162
0ed15e  add r1,#0x48
0ed162  LAB_0ed162: cmp r0,r1
0ed164  jmpr cc_C,0x0ed180
0ed166  bset 0xfda2.0xd
0ed168  movbz r0,0xf54c
0ed16c  jmpr cc_EQ,0x0ed180
0ed16e  movb RL2,0xf557
0ed172  cmpb RL2,#0x10
0ed176  jmpr cc_EQ,0x0ed17e
0ed178  cmpb RL2,#0x16
0ed17c  jmpr cc_NE,0x0ed180
0ed17e  LAB_0ed17e: bset 0xff82.0x7
0ed180  LAB_0ed180: movb RL2,0xf558
0ed184  cmpb RL2,#0xa
0ed188  jmpr cc_NE,0x0ed21e
0ed18a  bcmp 0xfda6.0xf,0xfda2.0xb
0ed18e  jmpr cc_NN,0x0ed1fa
0ed190  movbz r0,0xf555
0ed194  add r0,#0x9
0ed198  cmp r0,#0x48
0ed19c  jmpr cc_ULE,0x0ed1a2
0ed19e  sub r0,#0x48
0ed1a2  LAB_0ed1a2: mov 0xfe8c,r0
0ed1a6  movbz r0,0xf56b
0ed1aa  sub r0,#0x9
0ed1ae  cmp r0,#0x0
0ed1b0  jmpr cc_SGE,0x0ed1b6
0ed1b2  add r0,#0x48
0ed1b6  LAB_0ed1b6: movbz r1,0xf56b
0ed1ba  sub r1,0xfe8c
0ed1be  cmp r1,#0x0
0ed1c0  jmpr cc_SGE,0x0ed1c6
0ed1c2  add r1,#0x48
0ed1c6  LAB_0ed1c6: cmp r0,r1
0ed1c8  jmpr cc_C,0x0ed26c
0ed1ca  neg r0
0ed1cc  jmpr cc_EQ,0x0ed1f6
0ed1ce  cmp r0,#0x0
0ed1d0  jmpr cc_SGE,0x0ed1d6
0ed1d2  add r0,#0x48
0ed1d6  LAB_0ed1d6: mov r1,0xf984
0ed1da  mulu r0,r1
0ed1dc  cmp 0xfe0c,#0x3
0ed1e0  jmpr cc_UGT,0x0ed1f6
0ed1e2  mov r0,0xfe0e
0ed1e6  mov r1,0xfe0c
0ed1ea  shl r1,#0xe
0ed1ec  shr r0,#0x2
0ed1ee  or r0,r1
0ed1f0  cmp r0,0xf8d8
0ed1f4  jmpr cc_C,0x0ed26c
0ed1f6  LAB_0ed1f6: bset 0xff84.0x7
0ed1f8  jmpr cc_UC,0x0ed26c
0ed1fa  LAB_0ed1fa: movbz r0,0xf56b
0ed1fe  sub r0,r3
0ed200  cmp r0,#0x0
0ed202  jmpr cc_SGE,0x0ed208
0ed204  add r0,#0x48
0ed208  LAB_0ed208: mov r1,0xfe8c
0ed20c  sub r1,r3
0ed20e  cmp r1,#0x0
0ed210  jmpr cc_SGE,0x0ed216
0ed212  add r1,#0x48
0ed216  LAB_0ed216: cmp r0,r1
0ed218  jmpr cc_C,0x0ed26c
0ed21a  bset 0xff84.0x7
0ed21c  jmpr cc_UC,0x0ed26c
0ed21e  LAB_0ed21e: jnb 0xfda6.0xf,0x0ed26c
0ed222  cmpb RL2,#0x10
0ed226  jmpr cc_EQ,0x0ed234
0ed228  cmpb RL2,#0x16
0ed22c  jmpr cc_EQ,0x0ed234
0ed22e  cmpb RL2,#0x12
0ed232  jmpr cc_NE,0x0ed26c
0ed234  LAB_0ed234: movbz r0,0xf56b
0ed238  sub r0,r3
0ed23a  cmp r0,#0x0
0ed23c  jmpr cc_SGE,0x0ed242
0ed23e  add r0,#0x48
0ed242  LAB_0ed242: mov r1,#0x9
0ed244  sub r1,r3
0ed246  cmp r1,#0x0
0ed248  jmpr cc_SGE,0x0ed24e
0ed24a  add r1,#0x48
0ed24e  LAB_0ed24e: cmp r0,r1
0ed250  jmpr cc_C,0x0ed26c
0ed252  bset 0xfda2.0xf
0ed254  movbz r0,0xf54c
0ed258  jmpr cc_EQ,0x0ed26c
0ed25a  movb RL2,0xf558
0ed25e  cmpb RL2,#0x10
0ed262  jmpr cc_EQ,0x0ed26a
0ed264  cmpb RL2,#0x16
0ed268  jmpr cc_NE,0x0ed26c
0ed26a  LAB_0ed26a: bset 0xff84.0x7
0ed26c  LAB_0ed26c: movb RL2,0xf559
0ed270  cmpb RL2,#0xa
0ed274  jmpr cc_NE,0x0ed30a
0ed276  bcmp 0xfda6.0xf,0xfda2.0xb
0ed27a  jmpr cc_NN,0x0ed2e6
0ed27c  movbz r0,0xf555
0ed280  add r0,#0x1b
0ed284  cmp r0,#0x48
0ed288  jmpr cc_ULE,0x0ed28e
0ed28a  sub r0,#0x48
0ed28e  LAB_0ed28e: mov 0xfe82,r0
0ed292  movbz r0,0xf56b
0ed296  sub r0,#0x1b
0ed29a  cmp r0,#0x0
0ed29c  jmpr cc_SGE,0x0ed2a2
0ed29e  add r0,#0x48
0ed2a2  LAB_0ed2a2: movbz r1,0xf56b
0ed2a6  sub r1,0xfe82
0ed2aa  cmp r1,#0x0
0ed2ac  jmpr cc_SGE,0x0ed2b2
0ed2ae  add r1,#0x48
0ed2b2  LAB_0ed2b2: cmp r0,r1
0ed2b4  jmpr cc_C,0x0ed35a
0ed2b6  neg r0
0ed2b8  jmpr cc_EQ,0x0ed2e2
0ed2ba  cmp r0,#0x0
0ed2bc  jmpr cc_SGE,0x0ed2c2
0ed2be  add r0,#0x48
0ed2c2  LAB_0ed2c2: mov r1,0xf984
0ed2c6  mulu r0,r1
0ed2c8  cmp 0xfe0c,#0x3
0ed2cc  jmpr cc_UGT,0x0ed2e2
0ed2ce  mov r0,0xfe0e
0ed2d2  mov r1,0xfe0c
0ed2d6  shl r1,#0xe
0ed2d8  shr r0,#0x2
0ed2da  or r0,r1
0ed2dc  cmp r0,0xf8d8
0ed2e0  jmpr cc_C,0x0ed35a
0ed2e2  LAB_0ed2e2: bset 0xff7a.0x7
0ed2e4  jmpr cc_UC,0x0ed35a
0ed2e6  LAB_0ed2e6: movbz r0,0xf56b
0ed2ea  sub r0,r3
0ed2ec  cmp r0,#0x0
0ed2ee  jmpr cc_SGE,0x0ed2f4
0ed2f0  add r0,#0x48
0ed2f4  LAB_0ed2f4: mov r1,0xfe82
0ed2f8  sub r1,r3
0ed2fa  cmp r1,#0x0
0ed2fc  jmpr cc_SGE,0x0ed302
0ed2fe  add r1,#0x48
0ed302  LAB_0ed302: cmp r0,r1
0ed304  jmpr cc_C,0x0ed35a
0ed306  bset 0xff7a.0x7
0ed308  jmpr cc_UC,0x0ed35a
0ed30a  LAB_0ed30a: jnb 0xfda6.0xf,0x0ed35a
0ed30e  cmpb RL2,#0x10
0ed312  jmpr cc_EQ,0x0ed320
0ed314  cmpb RL2,#0x16
0ed318  jmpr cc_EQ,0x0ed320
0ed31a  cmpb RL2,#0x12
0ed31e  jmpr cc_NE,0x0ed35a
0ed320  LAB_0ed320: movbz r0,0xf56b
0ed324  sub r0,r3
0ed326  cmp r0,#0x0
0ed328  jmpr cc_SGE,0x0ed32e
0ed32a  add r0,#0x48
0ed32e  LAB_0ed32e: mov r1,#0x1b
0ed332  sub r1,r3
0ed334  cmp r1,#0x0
0ed336  jmpr cc_SGE,0x0ed33c
0ed338  add r1,#0x48
0ed33c  LAB_0ed33c: cmp r0,r1
0ed33e  jmpr cc_C,0x0ed35a
0ed340  bset 0xfda4.0x1
0ed342  movbz r0,0xf54c
0ed346  jmpr cc_EQ,0x0ed35a
0ed348  movb RL2,0xf559
0ed34c  cmpb RL2,#0x10
0ed350  jmpr cc_EQ,0x0ed358
0ed352  cmpb RL2,#0x16
0ed356  jmpr cc_NE,0x0ed35a
0ed358  LAB_0ed358: bset 0xff7a.0x7
0ed35a  LAB_0ed35a: movb RL2,0xf55a
0ed35e  cmpb RL2,#0xa
0ed362  jmpr cc_NE,0x0ed3f8
0ed364  bcmp 0xfda6.0xf,0xfda2.0xb
0ed368  jmpr cc_NN,0x0ed3d4
0ed36a  movbz r0,0xf555
0ed36e  add r0,#0x2d
0ed372  cmp r0,#0x48
0ed376  jmpr cc_ULE,0x0ed37c
0ed378  sub r0,#0x48
0ed37c  LAB_0ed37c: mov 0xfe88,r0
0ed380  movbz r0,0xf56b
0ed384  sub r0,#0x2d
0ed388  cmp r0,#0x0
0ed38a  jmpr cc_SGE,0x0ed390
0ed38c  add r0,#0x48
0ed390  LAB_0ed390: movbz r1,0xf56b
0ed394  sub r1,0xfe88
0ed398  cmp r1,#0x0
0ed39a  jmpr cc_SGE,0x0ed3a0
0ed39c  add r1,#0x48
0ed3a0  LAB_0ed3a0: cmp r0,r1
0ed3a2  jmpr cc_C,0x0ed448
0ed3a4  neg r0
0ed3a6  jmpr cc_EQ,0x0ed3d0
0ed3a8  cmp r0,#0x0
0ed3aa  jmpr cc_SGE,0x0ed3b0
0ed3ac  add r0,#0x48
0ed3b0  LAB_0ed3b0: mov r1,0xf984
0ed3b4  mulu r0,r1
0ed3b6  cmp 0xfe0c,#0x3
0ed3ba  jmpr cc_UGT,0x0ed3d0
0ed3bc  mov r0,0xfe0e
0ed3c0  mov r1,0xfe0c
0ed3c4  shl r1,#0xe
0ed3c6  shr r0,#0x2
0ed3c8  or r0,r1
0ed3ca  cmp r0,0xf8d8
0ed3ce  jmpr cc_C,0x0ed448
0ed3d0  LAB_0ed3d0: bset 0xff80.0x7
0ed3d2  jmpr cc_UC,0x0ed448
0ed3d4  LAB_0ed3d4: movbz r0,0xf56b
0ed3d8  sub r0,r3
0ed3da  cmp r0,#0x0
0ed3dc  jmpr cc_SGE,0x0ed3e2
0ed3de  add r0,#0x48
0ed3e2  LAB_0ed3e2: mov r1,0xfe88
0ed3e6  sub r1,r3
0ed3e8  cmp r1,#0x0
0ed3ea  jmpr cc_SGE,0x0ed3f0
0ed3ec  add r1,#0x48
0ed3f0  LAB_0ed3f0: cmp r0,r1
0ed3f2  jmpr cc_C,0x0ed448
0ed3f4  bset 0xff80.0x7
0ed3f6  jmpr cc_UC,0x0ed448
0ed3f8  LAB_0ed3f8: jnb 0xfda6.0xf,0x0ed448
0ed3fc  cmpb RL2,#0x10
0ed400  jmpr cc_EQ,0x0ed40e
0ed402  cmpb RL2,#0x16
0ed406  jmpr cc_EQ,0x0ed40e
0ed408  cmpb RL2,#0x12
0ed40c  jmpr cc_NE,0x0ed448
0ed40e  LAB_0ed40e: movbz r0,0xf56b
0ed412  sub r0,r3
0ed414  cmp r0,#0x0
0ed416  jmpr cc_SGE,0x0ed41c
0ed418  add r0,#0x48
0ed41c  LAB_0ed41c: mov r1,#0x2d
0ed420  sub r1,r3
0ed422  cmp r1,#0x0
0ed424  jmpr cc_SGE,0x0ed42a
0ed426  add r1,#0x48
0ed42a  LAB_0ed42a: cmp r0,r1
0ed42c  jmpr cc_C,0x0ed448
0ed42e  bset 0xfda4.0x3
0ed430  movbz r0,0xf54c
0ed434  jmpr cc_EQ,0x0ed448
0ed436  movb RL2,0xf55a
0ed43a  cmpb RL2,#0x10
0ed43e  jmpr cc_EQ,0x0ed446
0ed440  cmpb RL2,#0x16
0ed444  jmpr cc_NE,0x0ed448
0ed446  LAB_0ed446: bset 0xff80.0x7
0ed448  LAB_0ed448: movbz r3,0xf56b
0ed44c  bmov 0xfda2.0xb,0xfda6.0xf
0ed450  LAB_0ed450: pop 0xfe0e
0ed452  pop 0xfe0c
0ed454  pop 0xff0e
0ed456  pop 0xfe10
0ed458  reti
*/
