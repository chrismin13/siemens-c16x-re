// inj_isr_xp2 @ 09f0d0  (2014 bytes)

/* Interrupt XP2 (started by software, once per ignition event): schedules the prime and cranking
   injections at start tooth 0xCD24 + 107. Needs crank sync FD8C.5; own paths for cam-only sync
   (FD8E.2) and FD86.3 */

void inj_isr_xp2(void)

{
  ushort uVar1;
  ushort uVar2;
  int iVar3;
  byte bVar4;
  undefined1 *puVar5;
  undefined1 *puVar6;
  short in_r2;
  char in_RL3;
  char in_RH3;
  char in_RL4;
  char in_RH4;
  
  __atomic(1);
  PSW = PSW & 0xfff | 0x7000;
  if ((bool)((byte)((v_crk_flags & 0x20) >> 5) & (byte)((v_crk_flags & 0x20) >> 5))) {
    if ((bool)((byte)((v_crk_flags2 & 4) >> 2) & (byte)((v_crk_flags2 & 4) >> 2))) {
      DAT_00e7e0 = 0;
      __atomic(1);
      CC0IC = CC0IC & 0xff7f;
      __atomic(1);
      CC2IC = CC2IC & 0xff7f;
      __atomic(1);
      CC3IC = CC3IC & 0xff7f;
      DAT_00fd86 = DAT_00fd86 & 0x55ff;
      __atomic(1);
      CCM0 = 0xff;
      P2 = P2 | 0xf;
      CC1IC = CC1IC & 0xff7f;
      goto LAB_09f32a;
    }
    if ((bool)((byte)((DAT_00fd86 & 8) >> 3) & (byte)((DAT_00fd86 & 8) >> 3))) {
      if (in_RL3 == '\n') {
        CCM0 = CCM0 & 0xfff9 | 0xf;
      }
      if (in_RH3 == '\n') {
        CCM0 = CCM0 & 0xf0ff | 0x600;
      }
      if (in_RL4 == '\n') {
        CCM0 = CCM0 & 0xfff | 0x6000;
      }
      if (in_RH4 == '\n') {
        CCM0 = CCM0 & 0xff9f | 0xf0;
      }
      goto LAB_09f32a;
    }
    if (in_RL3 == '\n') {
      if ((DAT_00fd86 & 0x80) == 0) {
        CC0 = (undefined1 *)(DAT_00cd24 + 0x6b);
        if (0x78 < CC0) {
          CC0 = (undefined1 *)(DAT_00cd24 - 0xd);
        }
      }
      CCM0 = CCM0 & 0xfff9 | 0xf;
      puVar5 = (undefined1 *)(T0 - 0x6b);
      if ((short)puVar5 < 0) {
        puVar5 = (undefined1 *)(T0 + 0xd);
      }
      puVar6 = (undefined1 *)(T0 - (short)CC0);
      if ((short)puVar6 < 0) {
        puVar6 = puVar6 + 0x78;
      }
      if (puVar6 <= puVar5) {
        puVar5 = (undefined1 *)-(short)puVar5;
        if (puVar5 != (undefined1 *)0x0) {
          if ((short)puVar5 < 0) {
            puVar5 = puVar5 + 0x78;
          }
          if (((short)((short)puVar5 - (ushort)DAT_00cd25) < 0) ||
             ((iVar3 = (uint)((short)puVar5 - (ushort)DAT_00cd25) * (uint)v_tooth_period,
              (short)((uint)iVar3 >> 0x10) == 0 && ((ushort)iVar3 < v_start_prime_qty))))
          goto LAB_09f16a;
        }
        CC0IC = CC0IC | 0x80;
      }
    }
LAB_09f16a:
    if (in_RH3 == '\n') {
      if ((DAT_00fd86 & 0x80) == 0) {
        CC2 = (undefined1 *)(DAT_00cd24 + 0x11);
        if (0x78 < CC2) {
          CC2 = (undefined1 *)(DAT_00cd24 - 0x67);
        }
      }
      CCM0 = CCM0 & 0xf0ff | 0x600;
      puVar5 = (undefined1 *)(T0 - 0x11);
      if ((short)puVar5 < 0) {
        puVar5 = (undefined1 *)(T0 + 0x67);
      }
      puVar6 = (undefined1 *)(T0 - (short)CC2);
      if ((short)puVar6 < 0) {
        puVar6 = puVar6 + 0x78;
      }
      if (puVar6 <= puVar5) {
        puVar5 = (undefined1 *)-(short)puVar5;
        if (puVar5 != (undefined1 *)0x0) {
          if ((short)puVar5 < 0) {
            puVar5 = puVar5 + 0x78;
          }
          if (((short)((short)puVar5 - (ushort)DAT_00cd25) < 0) ||
             ((iVar3 = (uint)((short)puVar5 - (ushort)DAT_00cd25) * (uint)v_tooth_period,
              (short)((uint)iVar3 >> 0x10) == 0 && ((ushort)iVar3 < v_start_prime_qty))))
          goto LAB_09f1da;
        }
        CC2IC = CC2IC | 0x80;
      }
    }
LAB_09f1da:
    if (in_RL4 == '\n') {
      if ((DAT_00fd86 & 0x80) == 0) {
        CC3 = (undefined1 *)(DAT_00cd24 + 0x2f);
        if (0x78 < CC3) {
          CC3 = (undefined1 *)(DAT_00cd24 - 0x49);
        }
      }
      CCM0 = CCM0 & 0xfff | 0x6000;
      puVar5 = (undefined1 *)(T0 - 0x2f);
      if ((short)puVar5 < 0) {
        puVar5 = (undefined1 *)(T0 + 0x49);
      }
      puVar6 = (undefined1 *)(T0 - (short)CC3);
      if ((short)puVar6 < 0) {
        puVar6 = puVar6 + 0x78;
      }
      if (puVar6 <= puVar5) {
        puVar5 = (undefined1 *)-(short)puVar5;
        if (puVar5 != (undefined1 *)0x0) {
          if ((short)puVar5 < 0) {
            puVar5 = puVar5 + 0x78;
          }
          if (((short)((short)puVar5 - (ushort)DAT_00cd25) < 0) ||
             ((iVar3 = (uint)((short)puVar5 - (ushort)DAT_00cd25) * (uint)v_tooth_period,
              (short)((uint)iVar3 >> 0x10) == 0 && ((ushort)iVar3 < v_start_prime_qty))))
          goto LAB_09f24a;
        }
        CC3IC = CC3IC | 0x80;
      }
    }
LAB_09f24a:
    if (in_RH4 == '\n') {
      if ((DAT_00fd86 & 0x80) == 0) {
        CC1 = (undefined1 *)(DAT_00cd24 + 0x4d);
        if (0x78 < CC1) {
          CC1 = (undefined1 *)(DAT_00cd24 - 0x2b);
        }
      }
      CCM0 = CCM0 & 0xff9f | 0xf0;
      puVar5 = (undefined1 *)(T0 - 0x4d);
      if ((short)puVar5 < 0) {
        puVar5 = (undefined1 *)(T0 + 0x2b);
      }
      puVar6 = (undefined1 *)(T0 - (short)CC1);
      if ((short)puVar6 < 0) {
        puVar6 = puVar6 + 0x78;
      }
      if (puVar6 <= puVar5) {
        puVar5 = (undefined1 *)-(short)puVar5;
        if (puVar5 != (undefined1 *)0x0) {
          if ((short)puVar5 < 0) {
            puVar5 = puVar5 + 0x78;
          }
          if (((short)((short)puVar5 - (ushort)DAT_00cd25) < 0) ||
             ((iVar3 = (uint)((short)puVar5 - (ushort)DAT_00cd25) * (uint)v_tooth_period,
              (short)((uint)iVar3 >> 0x10) == 0 && ((ushort)iVar3 < v_start_prime_qty))))
          goto LAB_09f32a;
        }
        CC1IC = CC1IC | 0x80;
      }
    }
LAB_09f32a:
    if (T0 < 0x3d) {
      CC25 = 0x11;
    }
    else {
      CC25 = 0x4d;
    }
    if (T0 < CC25) {
      return;
    }
    SSCTIC = SSCTIC | 0x80;
    return;
  }
  if ((DAT_00fd86 & 0x40) != 0) {
    if (((!(bool)((byte)(v_crk_flags2 >> 8) & 1)) || (DAT_00e7e0 == 0)) || (v_start_prime_qty == 0))
    {
      __atomic(1);
      __atomic(1);
      __atomic(1);
      __atomic(1);
      DAT_00e7e0 = 0;
      DAT_00fd86 = DAT_00fd86 & 0xffbf;
      CCM0 = 0xff;
      CC0IC = CC0IC & 0xff7f;
      CC1IC = CC1IC & 0xff7f;
      CC2IC = CC2IC & 0xff7f;
      CC3IC = CC3IC & 0xff7f;
      P2 = P2 | 0xf;
      return;
    }
    uVar1 = DAT_00fd86 & 0xff3f | ((v_crk_flags & 0x200) >> 9) << 7;
    uVar2 = (P2 & 0x2000) >> 0xd ^ (v_crk_flags2 & 0x80) >> 7;
    if ((DAT_00e7e0 & 1) != 0) {
      if ((DAT_00fd86 & 8) == 0) {
        if (uVar2 == 1) {
          if ((v_crk_flags & 0x200) == 0) {
            puVar5 = (undefined1 *)&DAT_07001e;
          }
          else {
            puVar5 = (undefined1 *)(ushort)DAT_00cd24;
          }
          CC0 = puVar5 + 0x6b;
          if ((undefined1 *)((short)&DAT_070077 + 1) < CC0) {
            CC0 = puVar5 + -0xd;
          }
          if ((undefined1 *)(ushort)v_crk_tooth_no == CC0) {
            CC0IC = CC0IC | 0x80;
          }
        }
        else {
          CC0IC = CC0IC | 0x80;
        }
      }
      else {
        CC0 = (undefined1 *)(DAT_00cd24 + 0x6b);
        if ((undefined1 *)((short)&DAT_070077 + 1) < CC0) {
          CC0 = (undefined1 *)(DAT_00cd24 - 0xd);
        }
      }
    }
    if ((DAT_00e7e0 & 2) != 0) {
      if ((DAT_00fd86 & 8) == 0) {
        if (uVar2 == 0) {
          if ((v_crk_flags & 0x200) == 0) {
            puVar5 = (undefined1 *)&DAT_07001e;
          }
          else {
            puVar5 = (undefined1 *)(ushort)DAT_00cd24;
          }
          CC2 = puVar5 + 0x11;
          if ((undefined1 *)((short)&DAT_070077 + 1) < CC2) {
            CC2 = puVar5 + -0x67;
          }
          if ((undefined1 *)(ushort)v_crk_tooth_no == CC2) {
            CC2IC = CC2IC | 0x80;
          }
        }
        else {
          CC2IC = CC2IC | 0x80;
        }
      }
      else {
        CC2 = (undefined1 *)(DAT_00cd24 + 0x11);
        if ((undefined1 *)((short)&DAT_070077 + 1) < CC2) {
          CC2 = (undefined1 *)(DAT_00cd24 - 0x67);
        }
      }
    }
    if ((DAT_00e7e0 & 4) != 0) {
      if ((DAT_00fd86 & 8) == 0) {
        if (uVar2 == 0) {
          if ((v_crk_flags & 0x200) == 0) {
            puVar5 = (undefined1 *)&DAT_07001e;
          }
          else {
            puVar5 = (undefined1 *)(ushort)DAT_00cd24;
          }
          CC3 = puVar5 + 0x2f;
          if ((undefined1 *)((short)&DAT_070077 + 1) < CC3) {
            CC3 = puVar5 + -0x49;
          }
          if ((undefined1 *)(ushort)v_crk_tooth_no == CC3) {
            CC3IC = CC3IC | 0x80;
          }
        }
        else {
          CC3IC = CC3IC | 0x80;
        }
      }
      else {
        CC3 = (undefined1 *)(DAT_00cd24 + 0x2f);
        if ((undefined1 *)((short)&DAT_070077 + 1) < CC3) {
          CC3 = (undefined1 *)(DAT_00cd24 - 0x49);
        }
      }
    }
    if ((DAT_00e7e0 & 8) == 0) {
      DAT_00fd86 = uVar1;
      return;
    }
    if ((DAT_00fd86 & 8) != 0) {
      CC1 = (undefined1 *)(DAT_00cd24 + 0x4d);
      if (CC1 <= (short)&DAT_070077 + 1U) {
        DAT_00fd86 = uVar1;
        return;
      }
      DAT_00fd86 = uVar1;
      CC1 = (undefined1 *)(DAT_00cd24 - 0x2b);
      return;
    }
    if (uVar2 != 1) {
      DAT_00fd86 = uVar1;
      CC1IC = CC1IC | 0x80;
      return;
    }
    if ((v_crk_flags & 0x200) == 0) {
      puVar5 = (undefined1 *)&DAT_07001e;
    }
    else {
      puVar5 = (undefined1 *)(ushort)DAT_00cd24;
    }
    puVar6 = puVar5 + 0x4d;
    if ((short)&DAT_070077 + 1U < puVar6) {
      puVar6 = puVar5 + -0x2b;
    }
    if ((undefined1 *)(ushort)v_crk_tooth_no != puVar6) {
      DAT_00fd86 = uVar1;
      CC1 = puVar6;
      return;
    }
    DAT_00fd86 = uVar1;
    CC1 = puVar6;
    CC1IC = CC1IC | 0x80;
    return;
  }
  if ((bool)((byte)((DAT_00fd86 & 8) >> 3) & (byte)((DAT_00fd86 & 8) >> 3))) {
    return;
  }
  bVar4 = (byte)(v_crk_flags >> 8);
  if (in_RL3 == '\n') {
    if ((bool)((bVar4 & 2) >> 1 ^ (byte)((DAT_00fd86 & 0x80) >> 7))) {
      CC0 = (undefined1 *)(DAT_00cd24 + 0x6b);
      if ((undefined1 *)((short)&DAT_070077 + 1) < CC0) {
        CC0 = (undefined1 *)(DAT_00cd24 - 0xd);
      }
      puVar5 = (undefined1 *)(v_crk_tooth_no - 0x6b);
      if ((short)puVar5 < 0) {
        puVar5 = (undefined1 *)(v_crk_tooth_no + 0xd);
      }
      puVar6 = (undefined1 *)((ushort)v_crk_tooth_no - (short)CC0);
      if ((short)puVar6 < 0) {
        puVar6 = puVar6 + 0x78;
      }
      if (puVar6 <= puVar5) {
        puVar5 = (undefined1 *)-(short)puVar5;
        if (puVar5 != (undefined1 *)0x0) {
          if ((short)puVar5 < 0) {
            puVar5 = puVar5 + 0x78;
          }
          if (((short)(ZEXT24(puVar5) * (uint)v_tooth_period >> 0x10) == 0) &&
             ((ushort)(ZEXT24(puVar5) * (uint)v_tooth_period) < v_start_prime_qty)) goto LAB_09f638;
        }
        CC0IC = CC0IC | 0x80;
      }
    }
    else {
      puVar5 = (undefined1 *)((ushort)v_crk_tooth_no - in_r2);
      if ((short)puVar5 < 0) {
        puVar5 = puVar5 + 0x78;
      }
      puVar6 = CC0 + -in_r2;
      if ((short)puVar6 < 0) {
        puVar6 = puVar6 + 0x78;
      }
      if (puVar6 <= puVar5) {
        CC0IC = CC0IC | 0x80;
      }
    }
  }
  else if (((v_crk_flags & 0x200) != 0) && ((in_RL3 == '\x10' || (in_RL3 == '\x12')))) {
    puVar5 = (undefined1 *)((ushort)v_crk_tooth_no - in_r2);
    if ((short)puVar5 < 0) {
      puVar5 = puVar5 + 0x78;
    }
    puVar6 = (undefined1 *)(-in_r2 + 0x6b);
    if ((short)puVar6 < 0) {
      puVar6 = (undefined1 *)(-in_r2 + 0xe3);
    }
    if (((puVar6 <= puVar5) &&
        (uVar1 = DAT_00fd86 | 0x200, uVar2 = DAT_00fd86 & 0x10, DAT_00fd86 = uVar1, uVar2 != 0)) &&
       (in_RL3 == '\x10')) {
      v_odrvA_diag_ok = v_odrvA_diag_ok & 0xfeff;
      CC0IC = CC0IC | 0x80;
    }
  }
LAB_09f638:
  if (in_RH3 == '\n') {
    if ((bool)((bVar4 & 2) >> 1 ^ (byte)((DAT_00fd86 & 0x80) >> 7))) {
      CC2 = (undefined1 *)(DAT_00cd24 + 0x11);
      if ((undefined1 *)((short)&DAT_070077 + 1) < CC2) {
        CC2 = (undefined1 *)(DAT_00cd24 - 0x67);
      }
      puVar5 = (undefined1 *)(v_crk_tooth_no - 0x11);
      if ((short)puVar5 < 0) {
        puVar5 = (undefined1 *)(v_crk_tooth_no + 0x67);
      }
      puVar6 = (undefined1 *)((ushort)v_crk_tooth_no - (short)CC2);
      if ((short)puVar6 < 0) {
        puVar6 = puVar6 + 0x78;
      }
      if (puVar6 <= puVar5) {
        puVar5 = (undefined1 *)-(short)puVar5;
        if (puVar5 != (undefined1 *)0x0) {
          if ((short)puVar5 < 0) {
            puVar5 = puVar5 + 0x78;
          }
          if (((short)(ZEXT24(puVar5) * (uint)v_tooth_period >> 0x10) == 0) &&
             ((ushort)(ZEXT24(puVar5) * (uint)v_tooth_period) < v_start_prime_qty)) goto LAB_09f704;
        }
        CC2IC = CC2IC | 0x80;
      }
    }
    else {
      puVar5 = (undefined1 *)((ushort)v_crk_tooth_no - in_r2);
      if ((short)puVar5 < 0) {
        puVar5 = puVar5 + 0x78;
      }
      puVar6 = CC2 + -in_r2;
      if ((short)puVar6 < 0) {
        puVar6 = puVar6 + 0x78;
      }
      if (puVar6 <= puVar5) {
        CC2IC = CC2IC | 0x80;
      }
    }
  }
  else if (((v_crk_flags & 0x200) != 0) && ((in_RH3 == '\x10' || (in_RH3 == '\x12')))) {
    puVar5 = (undefined1 *)((ushort)v_crk_tooth_no - in_r2);
    if ((short)puVar5 < 0) {
      puVar5 = puVar5 + 0x78;
    }
    puVar6 = (undefined1 *)(-in_r2 + 0x11);
    if ((short)puVar6 < 0) {
      puVar6 = (undefined1 *)(-in_r2 + 0x89);
    }
    if (((puVar6 <= puVar5) &&
        (uVar1 = DAT_00fd86 | 0x800, uVar2 = DAT_00fd86 & 0x10, DAT_00fd86 = uVar1, uVar2 != 0)) &&
       (in_RH3 == '\x10')) {
      v_odrvA_diag_ok = v_odrvA_diag_ok & 0xefff;
      CC2IC = CC2IC | 0x80;
    }
  }
LAB_09f704:
  if (in_RL4 == '\n') {
    if ((bool)((bVar4 & 2) >> 1 ^ (byte)((DAT_00fd86 & 0x80) >> 7))) {
      CC3 = (undefined1 *)(DAT_00cd24 + 0x2f);
      if ((undefined1 *)((short)&DAT_070077 + 1) < CC3) {
        CC3 = (undefined1 *)(DAT_00cd24 - 0x49);
      }
      puVar5 = (undefined1 *)(v_crk_tooth_no - 0x2f);
      if ((short)puVar5 < 0) {
        puVar5 = (undefined1 *)(v_crk_tooth_no + 0x49);
      }
      puVar6 = (undefined1 *)((ushort)v_crk_tooth_no - (short)CC3);
      if ((short)puVar6 < 0) {
        puVar6 = puVar6 + 0x78;
      }
      if (puVar6 <= puVar5) {
        puVar5 = (undefined1 *)-(short)puVar5;
        if (puVar5 != (undefined1 *)0x0) {
          if ((short)puVar5 < 0) {
            puVar5 = puVar5 + 0x78;
          }
          if (((short)(ZEXT24(puVar5) * (uint)v_tooth_period >> 0x10) == 0) &&
             ((ushort)(ZEXT24(puVar5) * (uint)v_tooth_period) < v_start_prime_qty)) goto LAB_09f7d0;
        }
        CC3IC = CC3IC | 0x80;
      }
    }
    else {
      puVar5 = (undefined1 *)((ushort)v_crk_tooth_no - in_r2);
      if ((short)puVar5 < 0) {
        puVar5 = puVar5 + 0x78;
      }
      puVar6 = CC3 + -in_r2;
      if ((short)puVar6 < 0) {
        puVar6 = puVar6 + 0x78;
      }
      if (puVar6 <= puVar5) {
        CC3IC = CC3IC | 0x80;
      }
    }
  }
  else if (((v_crk_flags & 0x200) != 0) && ((in_RL4 == '\x10' || (in_RL4 == '\x12')))) {
    puVar5 = (undefined1 *)((ushort)v_crk_tooth_no - in_r2);
    if ((short)puVar5 < 0) {
      puVar5 = puVar5 + 0x78;
    }
    puVar6 = (undefined1 *)(-in_r2 + 0x2f);
    if ((short)puVar6 < 0) {
      puVar6 = (undefined1 *)(-in_r2 + 0xa7);
    }
    if (((puVar6 <= puVar5) &&
        (uVar1 = DAT_00fd86 | 0x2000, uVar2 = DAT_00fd86 & 0x10, DAT_00fd86 = uVar1, uVar2 != 0)) &&
       (in_RL4 == '\x10')) {
      v_odrvA_diag_ok = v_odrvA_diag_ok & 0xbfff;
      CC3IC = CC3IC | 0x80;
    }
  }
LAB_09f7d0:
  if (in_RH4 == '\n') {
    if ((bool)((bVar4 & 2) >> 1 ^ (byte)((DAT_00fd86 & 0x80) >> 7))) {
      CC1 = (undefined1 *)(DAT_00cd24 + 0x4d);
      if ((undefined1 *)((short)&DAT_070077 + 1) < CC1) {
        CC1 = (undefined1 *)(DAT_00cd24 - 0x2b);
      }
      puVar5 = (undefined1 *)(v_crk_tooth_no - 0x4d);
      if ((short)puVar5 < 0) {
        puVar5 = (undefined1 *)(v_crk_tooth_no + 0x2b);
      }
      puVar6 = (undefined1 *)((ushort)v_crk_tooth_no - (short)CC1);
      if ((short)puVar6 < 0) {
        puVar6 = puVar6 + 0x78;
      }
      if (puVar6 <= puVar5) {
        puVar5 = (undefined1 *)-(short)puVar5;
        if (puVar5 != (undefined1 *)0x0) {
          if ((short)puVar5 < 0) {
            puVar5 = puVar5 + 0x78;
          }
          if (((short)(ZEXT24(puVar5) * (uint)v_tooth_period >> 0x10) == 0) &&
             ((ushort)(ZEXT24(puVar5) * (uint)v_tooth_period) < v_start_prime_qty)) goto LAB_09f89c;
        }
        CC1IC = CC1IC | 0x80;
      }
    }
    else {
      puVar5 = (undefined1 *)((ushort)v_crk_tooth_no - in_r2);
      if ((short)puVar5 < 0) {
        puVar5 = puVar5 + 0x78;
      }
      puVar6 = CC1 + -in_r2;
      if ((short)puVar6 < 0) {
        puVar6 = puVar6 + 0x78;
      }
      if (puVar6 <= puVar5) {
        CC1IC = CC1IC | 0x80;
      }
    }
  }
  else if (((v_crk_flags & 0x200) != 0) && ((in_RH4 == '\x10' || (in_RH4 == '\x12')))) {
    puVar5 = (undefined1 *)((ushort)v_crk_tooth_no - in_r2);
    if ((short)puVar5 < 0) {
      puVar5 = puVar5 + 0x78;
    }
    puVar6 = (undefined1 *)(-in_r2 + 0x4d);
    if ((short)puVar6 < 0) {
      puVar6 = (undefined1 *)(-in_r2 + 0xc5);
    }
    if (((puVar6 <= puVar5) &&
        (uVar1 = DAT_00fd86 | 0x8000, uVar2 = DAT_00fd86 & 0x10, DAT_00fd86 = uVar1, uVar2 != 0)) &&
       (in_RH4 == '\x10')) {
      v_odrvA_diag_ok = v_odrvA_diag_ok & 0xfbff;
      CC1IC = CC1IC | 0x80;
    }
  }
LAB_09f89c:
  DAT_00fd86 = DAT_00fd86 & 0xff7f | ((v_crk_flags & 0x200) >> 9) << 7;
  return;
}


/* ---- disassembly ----
09f0d0  scxt 0xfe10,#0xf2f2
09f0d4  atomic #0x1
09f0d6  bfldh 0xff10,#0xf0,#0x70
09f0da  scxt 0xff0e,#0x0
09f0de  push 0xfe0c
09f0e0  push 0xfe0e
09f0e2  bcmp 0xfd8c.0x5,0xfd8c.0x5
09f0e6  jmpa cc_NC,0x09f356
09f0ea  bcmp 0xfd8e.0x2,0xfd8e.0x2
09f0ee  jmpa cc_C,0x09f2e6
09f0f2  bcmp 0xfd86.0x3,0xfd86.0x3
09f0f6  jmpa cc_C,0x09f2bc
09f0fa  cmpb RL3,#0xa
09f0fe  jmpr cc_NE,0x09f16a
09f100  jb 0xfd86.0x7,0x09f11a
09f104  movbz r0,0xcd24
09f108  add r0,#0x6b
09f10c  cmp r0,#0x78
09f110  jmpr cc_ULE,0x09f116
09f112  sub r0,#0x78
09f116  LAB_09f116: mov 0xfe80,r0
09f11a  LAB_09f11a: bfldl 0xff52,#0x6,#0xf
09f11e  mov r0,0xfe50
09f122  sub r0,#0x6b
09f126  cmp r0,#0x0
09f128  jmpr cc_SGE,0x09f12e
09f12a  add r0,#0x78
09f12e  LAB_09f12e: mov r1,0xfe50
09f132  sub r1,0xfe80
09f136  cmp r1,#0x0
09f138  jmpr cc_SGE,0x09f13e
09f13a  add r1,#0x78
09f13e  LAB_09f13e: cmp r0,r1
09f140  jmpr cc_C,0x09f16a
09f142  neg r0
09f144  jmpr cc_EQ,0x09f168
09f146  cmp r0,#0x0
09f148  jmpr cc_SGE,0x09f14e
09f14a  add r0,#0x78
09f14e  LAB_09f14e: movbz r1,0xcd25
09f152  sub r0,r1
09f154  jmpr cc_N,0x09f16a
09f156  mov r1,0xf77c
09f15a  mulu r0,r1
09f15c  cmp 0xfe0c,0xff1c
09f160  jmpr cc_NE,0x09f168
09f162  cmp 0xfe0e,0xf6b6
09f166  jmpr cc_C,0x09f16a
09f168  LAB_09f168: bset 0xff78.0x7
09f16a  LAB_09f16a: cmpb RH3,#0xa
09f16e  jmpr cc_NE,0x09f1da
09f170  jb 0xfd86.0x7,0x09f18a
09f174  movbz r0,0xcd24
09f178  add r0,#0x11
09f17c  cmp r0,#0x78
09f180  jmpr cc_ULE,0x09f186
09f182  sub r0,#0x78
09f186  LAB_09f186: mov 0xfe84,r0
09f18a  LAB_09f18a: bfldh 0xff52,#0xf,#0x6
09f18e  mov r0,0xfe50
09f192  sub r0,#0x11
09f196  cmp r0,#0x0
09f198  jmpr cc_SGE,0x09f19e
09f19a  add r0,#0x78
09f19e  LAB_09f19e: mov r1,0xfe50
09f1a2  sub r1,0xfe84
09f1a6  cmp r1,#0x0
09f1a8  jmpr cc_SGE,0x09f1ae
09f1aa  add r1,#0x78
09f1ae  LAB_09f1ae: cmp r0,r1
09f1b0  jmpr cc_C,0x09f1da
09f1b2  neg r0
09f1b4  jmpr cc_EQ,0x09f1d8
09f1b6  cmp r0,#0x0
09f1b8  jmpr cc_SGE,0x09f1be
09f1ba  add r0,#0x78
09f1be  LAB_09f1be: movbz r1,0xcd25
09f1c2  sub r0,r1
09f1c4  jmpr cc_N,0x09f1da
09f1c6  mov r1,0xf77c
09f1ca  mulu r0,r1
09f1cc  cmp 0xfe0c,0xff1c
09f1d0  jmpr cc_NE,0x09f1d8
09f1d2  cmp 0xfe0e,0xf6b6
09f1d6  jmpr cc_C,0x09f1da
09f1d8  LAB_09f1d8: bset 0xff7c.0x7
09f1da  LAB_09f1da: cmpb RL4,#0xa
09f1de  jmpr cc_NE,0x09f24a
09f1e0  jb 0xfd86.0x7,0x09f1fa
09f1e4  movbz r0,0xcd24
09f1e8  add r0,#0x2f
09f1ec  cmp r0,#0x78
09f1f0  jmpr cc_ULE,0x09f1f6
09f1f2  sub r0,#0x78
09f1f6  LAB_09f1f6: mov 0xfe86,r0
09f1fa  LAB_09f1fa: bfldh 0xff52,#0xf0,#0x60
09f1fe  mov r0,0xfe50
09f202  sub r0,#0x2f
09f206  cmp r0,#0x0
09f208  jmpr cc_SGE,0x09f20e
09f20a  add r0,#0x78
09f20e  LAB_09f20e: mov r1,0xfe50
09f212  sub r1,0xfe86
09f216  cmp r1,#0x0
09f218  jmpr cc_SGE,0x09f21e
09f21a  add r1,#0x78
09f21e  LAB_09f21e: cmp r0,r1
09f220  jmpr cc_C,0x09f24a
09f222  neg r0
09f224  jmpr cc_EQ,0x09f248
09f226  cmp r0,#0x0
09f228  jmpr cc_SGE,0x09f22e
09f22a  add r0,#0x78
09f22e  LAB_09f22e: movbz r1,0xcd25
09f232  sub r0,r1
09f234  jmpr cc_N,0x09f24a
09f236  mov r1,0xf77c
09f23a  mulu r0,r1
09f23c  cmp 0xfe0c,0xff1c
09f240  jmpr cc_NE,0x09f248
09f242  cmp 0xfe0e,0xf6b6
09f246  jmpr cc_C,0x09f24a
09f248  LAB_09f248: bset 0xff7e.0x7
09f24a  LAB_09f24a: cmpb RH4,#0xa
09f24e  jmpr cc_NE,0x09f2ba
09f250  jb 0xfd86.0x7,0x09f26a
09f254  movbz r0,0xcd24
09f258  add r0,#0x4d
09f25c  cmp r0,#0x78
09f260  jmpr cc_ULE,0x09f266
09f262  sub r0,#0x78
09f266  LAB_09f266: mov 0xfe82,r0
09f26a  LAB_09f26a: bfldl 0xff52,#0x60,#0xf0
09f26e  mov r0,0xfe50
09f272  sub r0,#0x4d
09f276  cmp r0,#0x0
09f278  jmpr cc_SGE,0x09f27e
09f27a  add r0,#0x78
09f27e  LAB_09f27e: mov r1,0xfe50
09f282  sub r1,0xfe82
09f286  cmp r1,#0x0
09f288  jmpr cc_SGE,0x09f28e
09f28a  add r1,#0x78
09f28e  LAB_09f28e: cmp r0,r1
09f290  jmpr cc_C,0x09f2ba
09f292  neg r0
09f294  jmpr cc_EQ,0x09f2b8
09f296  cmp r0,#0x0
09f298  jmpr cc_SGE,0x09f29e
09f29a  add r0,#0x78
09f29e  LAB_09f29e: movbz r1,0xcd25
09f2a2  sub r0,r1
09f2a4  jmpr cc_N,0x09f2ba
09f2a6  mov r1,0xf77c
09f2aa  mulu r0,r1
09f2ac  cmp 0xfe0c,0xff1c
09f2b0  jmpr cc_NE,0x09f2b8
09f2b2  cmp 0xfe0e,0xf6b6
09f2b6  jmpr cc_C,0x09f2ba
09f2b8  LAB_09f2b8: bset 0xff7a.0x7
09f2ba  LAB_09f2ba: jmpr cc_UC,0x09f32a
09f2bc  LAB_09f2bc: cmpb RL3,#0xa
09f2c0  jmpr cc_NE,0x09f2c6
09f2c2  bfldl 0xff52,#0x6,#0xf
09f2c6  LAB_09f2c6: cmpb RH3,#0xa
09f2ca  jmpr cc_NE,0x09f2d0
09f2cc  bfldh 0xff52,#0xf,#0x6
09f2d0  LAB_09f2d0: cmpb RL4,#0xa
09f2d4  jmpr cc_NE,0x09f2da
09f2d6  bfldh 0xff52,#0xf0,#0x60
09f2da  LAB_09f2da: cmpb RH4,#0xa
09f2de  jmpr cc_NE,0x09f2e4
09f2e0  bfldl 0xff52,#0x60,#0xf0
09f2e4  LAB_09f2e4: jmpr cc_UC,0x09f32a
09f2e6  LAB_09f2e6: movb 0xe7e0,0xff1c
09f2ea  bclr 0xfd86.0x9
09f2ec  mov r5,#0x0
09f2ee  atomic #0x1
09f2f0  bfldl 0xff52,#0x0,#0xf
09f2f4  bset 0xffc0.0x0
09f2f6  bclr 0xff78.0x7
09f2f8  movb RL3,#0x2
09f2fa  bclr 0xfd86.0xb
09f2fc  mov r6,#0x0
09f2fe  atomic #0x1
09f300  bfldh 0xff52,#0xf,#0x0
09f304  bset 0xffc0.0x2
09f306  bclr 0xff7c.0x7
09f308  movb RH3,#0x2
09f30a  bclr 0xfd86.0xd
09f30c  mov r7,#0x0
09f30e  atomic #0x1
09f310  bfldh 0xff52,#0xf0,#0x0
09f314  bset 0xffc0.0x3
09f316  bclr 0xff7e.0x7
09f318  movb RL4,#0x2
09f31a  bclr 0xfd86.0xf
09f31c  mov r8,#0x0
09f31e  atomic #0x1
09f320  bfldl 0xff52,#0x0,#0xf0
09f324  bset 0xffc0.0x1
09f326  bclr 0xff7a.0x7
09f328  movb RH4,#0x2
09f32a  LAB_09f32a: extr #0x1
09f32c  cmp 0xfe50,#0x3c
09f330  jmpr cc_UGT,0x09f33c
09f332  mov 0xfe72,#0x11
09f336  mov r2,#0xe8a4
09f33a  jmpr cc_UC,0x09f344
09f33c  LAB_09f33c: mov 0xfe72,#0x4d
09f340  mov r2,#0xea30
09f344  LAB_09f344: extr #0x1
09f346  cmp 0xfe50,0xfe72
09f34a  jmpa cc_C,0x09f8a4
09f34e  extr #0x1
09f350  bset 0xff72.0x7
09f352  jmpa cc_UC,0x09f8a4
09f356  LAB_09f356: jbc 0xfd86.0x6,0x09f35e
09f35a  jmpa cc_UC,0x09f564
09f35e  LAB_09f35e: bcmp 0xfd8e.0x8,0xfd8e.0x8
09f362  jmpa cc_NC,0x09f524
09f366  cmpb 0xff1c,0xe7e0
09f36a  jmpa cc_EQ,0x09f524
09f36e  cmp 0xff1c,0xf6b6
09f372  jmpa cc_EQ,0x09f524
09f376  movbz r2,0xcd46
09f37a  bmov 0xfd86.0x7,0xfd8c.0x9
09f37e  bmov r1.0x0,0xffc0.0xd
09f382  bxor r1.0x0,0xfd8e.0x7
09f386  movbz r0,0xe7e0
09f38a  and r0,#0x1
09f38c  jmpr cc_EQ,0x09f3e8
09f38e  movb RL3,#0xa
09f390  mov r5,#0x0
09f392  jb 0xfd86.0x3,0x09f3d0
09f396  bmovn r1.0x1,r1.0x0
09f39a  jb r1.0x1,0x09f3cc
09f39e  jb 0xfd8c.0x9,0x09f3a8
09f3a2  mov r0,#0x1e
09f3a6  jmpr cc_UC,0x09f3ac
09f3a8  LAB_09f3a8: movbz r0,0xcd24
09f3ac  LAB_09f3ac: add r0,#0x6b
09f3b0  cmp r0,#0x78
09f3b4  jmpr cc_ULE,0x09f3ba
09f3b6  sub r0,#0x78
09f3ba  LAB_09f3ba: mov 0xfe80,r0
09f3be  movbz r0,0xcd46
09f3c2  cmp r0,0xfe80
09f3c6  jmpr cc_NE,0x09f3ec
09f3c8  bset 0xff78.0x7
09f3ca  jmpr cc_UC,0x09f3ec
09f3cc  LAB_09f3cc: bset 0xff78.0x7
09f3ce  jmpr cc_UC,0x09f3ec
09f3d0  LAB_09f3d0: movbz r0,0xcd24
09f3d4  add r0,#0x6b
09f3d8  cmp r0,#0x78
09f3dc  jmpr cc_ULE,0x09f3e2
09f3de  sub r0,#0x78
09f3e2  LAB_09f3e2: mov 0xfe80,r0
09f3e6  jmpr cc_UC,0x09f3ec
09f3e8  LAB_09f3e8: movb RL3,#0x12
09f3ec  LAB_09f3ec: movbz r0,0xe7e0
09f3f0  and r0,#0x2
09f3f2  jmpr cc_EQ,0x09f44e
09f3f4  movb RH3,#0xa
09f3f6  mov r6,#0x0
09f3f8  jb 0xfd86.0x3,0x09f436
09f3fc  bmov r1.0x1,r1.0x0
09f400  jb r1.0x1,0x09f432
09f404  jb 0xfd8c.0x9,0x09f40e
09f408  mov r0,#0x1e
09f40c  jmpr cc_UC,0x09f412
09f40e  LAB_09f40e: movbz r0,0xcd24
09f412  LAB_09f412: add r0,#0x11
09f416  cmp r0,#0x78
09f41a  jmpr cc_ULE,0x09f420
09f41c  caseD_8f: sub r0,#0x78
09f420  LAB_09f420: mov 0xfe84,r0
09f424  movbz r0,0xcd46
09f428  cmp r0,0xfe84
09f42c  jmpr cc_NE,0x09f452
09f42e  bset 0xff7c.0x7
09f430  jmpr cc_UC,0x09f452
09f432  LAB_09f432: bset 0xff7c.0x7
09f434  jmpr cc_UC,0x09f452
09f436  LAB_09f436: movbz r0,0xcd24
09f43a  add r0,#0x11
09f43e  cmp r0,#0x78
09f442  jmpr cc_ULE,0x09f448
09f444  sub r0,#0x78
09f448  LAB_09f448: mov 0xfe84,r0
09f44c  jmpr cc_UC,0x09f452
09f44e  LAB_09f44e: movb RH3,#0x12
09f452  LAB_09f452: movbz r0,0xe7e0
09f456  and r0,#0x4
09f458  jmpr cc_EQ,0x09f4b4
09f45a  movb RL4,#0xa
09f45c  mov r7,#0x0
09f45e  jb 0xfd86.0x3,0x09f49c
09f462  bmov r1.0x1,r1.0x0
09f466  jb r1.0x1,0x09f498
09f46a  jb 0xfd8c.0x9,0x09f474
09f46e  mov r0,#0x1e
09f472  jmpr cc_UC,0x09f478
09f474  LAB_09f474: movbz r0,0xcd24
09f478  LAB_09f478: add r0,#0x2f
09f47c  cmp r0,#0x78
09f480  jmpr cc_ULE,0x09f486
09f482  sub r0,#0x78
09f486  LAB_09f486: mov 0xfe86,r0
09f48a  movbz r0,0xcd46
09f48e  cmp r0,0xfe86
09f492  jmpr cc_NE,0x09f4b8
09f494  bset 0xff7e.0x7
09f496  jmpr cc_UC,0x09f4b8
09f498  LAB_09f498: bset 0xff7e.0x7
09f49a  jmpr cc_UC,0x09f4b8
09f49c  LAB_09f49c: movbz r0,0xcd24
09f4a0  add r0,#0x2f
09f4a4  cmp r0,#0x78
09f4a8  jmpr cc_ULE,0x09f4ae
09f4aa  sub r0,#0x78
09f4ae  LAB_09f4ae: mov 0xfe86,r0
09f4b2  jmpr cc_UC,0x09f4b8
09f4b4  LAB_09f4b4: movb RL4,#0x12
09f4b8  LAB_09f4b8: movbz r0,0xe7e0
09f4bc  and r0,#0x8
09f4c0  jmpr cc_EQ,0x09f51c
09f4c2  movb RH4,#0xa
09f4c4  mov r8,#0x0
09f4c6  jb 0xfd86.0x3,0x09f504
09f4ca  bmovn r1.0x1,r1.0x0
09f4ce  jb r1.0x1,0x09f500
09f4d2  jb 0xfd8c.0x9,0x09f4dc
09f4d6  mov r0,#0x1e
09f4da  jmpr cc_UC,0x09f4e0
09f4dc  LAB_09f4dc: movbz r0,0xcd24
09f4e0  LAB_09f4e0: add r0,#0x4d
09f4e4  cmp r0,#0x78
09f4e8  jmpr cc_ULE,0x09f4ee
09f4ea  sub r0,#0x78
09f4ee  LAB_09f4ee: mov 0xfe82,r0
09f4f2  movbz r0,0xcd46
09f4f6  cmp r0,0xfe82
09f4fa  jmpr cc_NE,0x09f520
09f4fc  bset 0xff7a.0x7
09f4fe  jmpr cc_UC,0x09f520
09f500  LAB_09f500: bset 0xff7a.0x7
09f502  jmpr cc_UC,0x09f520
09f504  LAB_09f504: movbz r0,0xcd24
09f508  add r0,#0x4d
09f50c  cmp r0,#0x78
09f510  jmpr cc_ULE,0x09f516
09f512  sub r0,#0x78
09f516  LAB_09f516: mov 0xfe82,r0
09f51a  jmpr cc_UC,0x09f520
09f51c  LAB_09f51c: movb RH4,#0x12
09f520  LAB_09f520: jmpa cc_UC,0x09f8a4
09f524  LAB_09f524: movb 0xe7e0,0xff1c
09f528  mov r5,#0x0
09f52a  atomic #0x1
09f52c  bfldl 0xff52,#0x0,#0xf
09f530  bset 0xffc0.0x0
09f532  bclr 0xff78.0x7
09f534  movb RL3,#0x2
09f536  mov r6,#0x0
09f538  atomic #0x1
09f53a  bfldh 0xff52,#0xf,#0x0
09f53e  bset 0xffc0.0x2
09f540  bclr 0xff7c.0x7
09f542  movb RH3,#0x2
09f544  mov r7,#0x0
09f546  atomic #0x1
09f548  bfldh 0xff52,#0xf0,#0x0
09f54c  bset 0xffc0.0x3
09f54e  bclr 0xff7e.0x7
09f550  movb RL4,#0x2
09f552  mov r8,#0x0
09f554  atomic #0x1
09f556  bfldl 0xff52,#0x0,#0xf0
09f55a  bset 0xffc0.0x1
09f55c  bclr 0xff7a.0x7
09f55e  movb RH4,#0x2
09f560  jmpa cc_UC,0x09f8a4
09f564  LAB_09f564: bcmp 0xfd86.0x3,0xfd86.0x3
09f568  jmpa cc_C,0x09f8a4
09f56c  cmpb RL3,#0xa
09f570  jmpr cc_NE,0x09f5f8
09f572  bcmp 0xfd8c.0x9,0xfd86.0x7
09f576  jmpr cc_NN,0x09f5d4
09f578  movbz r0,0xcd24
09f57c  add r0,#0x6b
09f580  cmp r0,#0x78
09f584  jmpr cc_ULE,0x09f58a
09f586  sub r0,#0x78
09f58a  LAB_09f58a: mov 0xfe80,r0
09f58e  movbz r0,0xcd46
09f592  sub r0,#0x6b
09f596  cmp r0,#0x0
09f598  jmpr cc_SGE,0x09f59e
09f59a  add r0,#0x78
09f59e  LAB_09f59e: movbz r1,0xcd46
09f5a2  sub r1,0xfe80
09f5a6  cmp r1,#0x0
09f5a8  jmpr cc_SGE,0x09f5ae
09f5aa  add r1,#0x78
09f5ae  LAB_09f5ae: cmp r0,r1
09f5b0  jmpr cc_C,0x09f638
09f5b2  neg r0
09f5b4  jmpr cc_EQ,0x09f5d0
09f5b6  cmp r0,#0x0
09f5b8  jmpr cc_SGE,0x09f5be
09f5ba  add r0,#0x78
09f5be  LAB_09f5be: mov r1,0xf77c
09f5c2  mulu r0,r1
09f5c4  cmp 0xfe0c,0xff1c
09f5c8  jmpr cc_NE,0x09f5d0
09f5ca  cmp 0xfe0e,0xf6b6
09f5ce  jmpr cc_C,0x09f638
09f5d0  LAB_09f5d0: bset 0xff78.0x7
09f5d2  jmpr cc_UC,0x09f638
09f5d4  LAB_09f5d4: movbz r0,0xcd46
09f5d8  sub r0,r2
09f5da  cmp r0,#0x0
09f5dc  jmpr cc_SGE,0x09f5e2
09f5de  add r0,#0x78
09f5e2  LAB_09f5e2: mov r1,0xfe80
09f5e6  sub r1,r2
09f5e8  cmp r1,#0x0
09f5ea  jmpr cc_SGE,0x09f5f0
09f5ec  add r1,#0x78
09f5f0  LAB_09f5f0: cmp r0,r1
09f5f2  jmpr cc_C,0x09f638
09f5f4  bset 0xff78.0x7
09f5f6  jmpr cc_UC,0x09f638
09f5f8  LAB_09f5f8: jnb 0xfd8c.0x9,0x09f638
09f5fc  cmpb RL3,#0x10
09f600  jmpr cc_EQ,0x09f608
09f602  cmpb RL3,#0x12
09f606  jmpr cc_NE,0x09f638
09f608  LAB_09f608: movbz r0,0xcd46
09f60c  sub r0,r2
09f60e  cmp r0,#0x0
09f610  jmpr cc_SGE,0x09f616
09f612  add r0,#0x78
09f616  LAB_09f616: mov r1,#0x6b
09f61a  sub r1,r2
09f61c  cmp r1,#0x0
09f61e  jmpr cc_SGE,0x09f624
09f620  add r1,#0x78
09f624  LAB_09f624: cmp r0,r1
09f626  jmpr cc_C,0x09f638
09f628  bset 0xfd86.0x9
09f62a  jnb 0xfd86.0x4,0x09f638
09f62e  cmpb RL3,#0x10
09f632  jmpr cc_NE,0x09f638
09f634  bclr 0xfdec.0x8
09f636  bset 0xff78.0x7
09f638  LAB_09f638: cmpb RH3,#0xa
09f63c  jmpr cc_NE,0x09f6c4
09f63e  bcmp 0xfd8c.0x9,0xfd86.0x7
09f642  jmpr cc_NN,0x09f6a0
09f644  movbz r0,0xcd24
09f648  add r0,#0x11
09f64c  cmp r0,#0x78
09f650  jmpr cc_ULE,0x09f656
09f652  sub r0,#0x78
09f656  LAB_09f656: mov 0xfe84,r0
09f65a  movbz r0,0xcd46
09f65e  sub r0,#0x11
09f662  cmp r0,#0x0
09f664  jmpr cc_SGE,0x09f66a
09f666  add r0,#0x78
09f66a  LAB_09f66a: movbz r1,0xcd46
09f66e  sub r1,0xfe84
09f672  cmp r1,#0x0
09f674  jmpr cc_SGE,0x09f67a
09f676  add r1,#0x78
09f67a  LAB_09f67a: cmp r0,r1
09f67c  jmpr cc_C,0x09f704
09f67e  neg r0
09f680  jmpr cc_EQ,0x09f69c
09f682  cmp r0,#0x0
09f684  jmpr cc_SGE,0x09f68a
09f686  add r0,#0x78
09f68a  LAB_09f68a: mov r1,0xf77c
09f68e  mulu r0,r1
09f690  cmp 0xfe0c,0xff1c
09f694  jmpr cc_NE,0x09f69c
09f696  cmp 0xfe0e,0xf6b6
09f69a  jmpr cc_C,0x09f704
09f69c  LAB_09f69c: bset 0xff7c.0x7
09f69e  jmpr cc_UC,0x09f704
09f6a0  LAB_09f6a0: movbz r0,0xcd46
09f6a4  sub r0,r2
09f6a6  cmp r0,#0x0
09f6a8  jmpr cc_SGE,0x09f6ae
09f6aa  add r0,#0x78
09f6ae  LAB_09f6ae: mov r1,0xfe84
09f6b2  sub r1,r2
09f6b4  cmp r1,#0x0
09f6b6  jmpr cc_SGE,0x09f6bc
09f6b8  add r1,#0x78
09f6bc  LAB_09f6bc: cmp r0,r1
09f6be  jmpr cc_C,0x09f704
09f6c0  bset 0xff7c.0x7
09f6c2  jmpr cc_UC,0x09f704
09f6c4  LAB_09f6c4: jnb 0xfd8c.0x9,0x09f704
09f6c8  cmpb RH3,#0x10
09f6cc  jmpr cc_EQ,0x09f6d4
09f6ce  cmpb RH3,#0x12
09f6d2  jmpr cc_NE,0x09f704
09f6d4  LAB_09f6d4: movbz r0,0xcd46
09f6d8  sub r0,r2
09f6da  cmp r0,#0x0
09f6dc  jmpr cc_SGE,0x09f6e2
09f6de  add r0,#0x78
09f6e2  LAB_09f6e2: mov r1,#0x11
09f6e6  sub r1,r2
09f6e8  cmp r1,#0x0
09f6ea  jmpr cc_SGE,0x09f6f0
09f6ec  add r1,#0x78
09f6f0  LAB_09f6f0: cmp r0,r1
09f6f2  jmpr cc_C,0x09f704
09f6f4  bset 0xfd86.0xb
09f6f6  jnb 0xfd86.0x4,0x09f704
09f6fa  cmpb RH3,#0x10
09f6fe  jmpr cc_NE,0x09f704
09f700  bclr 0xfdec.0xc
09f702  bset 0xff7c.0x7
09f704  LAB_09f704: cmpb RL4,#0xa
09f708  jmpr cc_NE,0x09f790
09f70a  bcmp 0xfd8c.0x9,0xfd86.0x7
09f70e  jmpr cc_NN,0x09f76c
09f710  movbz r0,0xcd24
09f714  add r0,#0x2f
09f718  cmp r0,#0x78
09f71c  jmpr cc_ULE,0x09f722
09f71e  sub r0,#0x78
09f722  LAB_09f722: mov 0xfe86,r0
09f726  movbz r0,0xcd46
09f72a  sub r0,#0x2f
09f72e  cmp r0,#0x0
09f730  jmpr cc_SGE,0x09f736
09f732  add r0,#0x78
09f736  LAB_09f736: movbz r1,0xcd46
09f73a  sub r1,0xfe86
09f73e  cmp r1,#0x0
09f740  jmpr cc_SGE,0x09f746
09f742  add r1,#0x78
09f746  LAB_09f746: cmp r0,r1
09f748  jmpr cc_C,0x09f7d0
09f74a  neg r0
09f74c  jmpr cc_EQ,0x09f768
09f74e  cmp r0,#0x0
09f750  jmpr cc_SGE,0x09f756
09f752  add r0,#0x78
09f756  LAB_09f756: mov r1,0xf77c
09f75a  mulu r0,r1
09f75c  cmp 0xfe0c,0xff1c
09f760  jmpr cc_NE,0x09f768
09f762  cmp 0xfe0e,0xf6b6
09f766  jmpr cc_C,0x09f7d0
09f768  LAB_09f768: bset 0xff7e.0x7
09f76a  jmpr cc_UC,0x09f7d0
09f76c  LAB_09f76c: movbz r0,0xcd46
09f770  sub r0,r2
09f772  cmp r0,#0x0
09f774  jmpr cc_SGE,0x09f77a
09f776  add r0,#0x78
09f77a  LAB_09f77a: mov r1,0xfe86
09f77e  sub r1,r2
09f780  cmp r1,#0x0
09f782  jmpr cc_SGE,0x09f788
09f784  add r1,#0x78
09f788  LAB_09f788: cmp r0,r1
09f78a  jmpr cc_C,0x09f7d0
09f78c  bset 0xff7e.0x7
09f78e  jmpr cc_UC,0x09f7d0
09f790  LAB_09f790: jnb 0xfd8c.0x9,0x09f7d0
09f794  cmpb RL4,#0x10
09f798  jmpr cc_EQ,0x09f7a0
09f79a  cmpb RL4,#0x12
09f79e  jmpr cc_NE,0x09f7d0
09f7a0  LAB_09f7a0: movbz r0,0xcd46
09f7a4  sub r0,r2
09f7a6  cmp r0,#0x0
09f7a8  jmpr cc_SGE,0x09f7ae
09f7aa  add r0,#0x78
09f7ae  LAB_09f7ae: mov r1,#0x2f
09f7b2  sub r1,r2
09f7b4  cmp r1,#0x0
09f7b6  jmpr cc_SGE,0x09f7bc
09f7b8  add r1,#0x78
09f7bc  LAB_09f7bc: cmp r0,r1
09f7be  jmpr cc_C,0x09f7d0
09f7c0  bset 0xfd86.0xd
09f7c2  jnb 0xfd86.0x4,0x09f7d0
09f7c6  cmpb RL4,#0x10
09f7ca  jmpr cc_NE,0x09f7d0
09f7cc  bclr 0xfdec.0xe
09f7ce  bset 0xff7e.0x7
09f7d0  LAB_09f7d0: cmpb RH4,#0xa
09f7d4  jmpr cc_NE,0x09f85c
09f7d6  bcmp 0xfd8c.0x9,0xfd86.0x7
09f7da  jmpr cc_NN,0x09f838
09f7dc  movbz r0,0xcd24
09f7e0  add r0,#0x4d
09f7e4  cmp r0,#0x78
09f7e8  jmpr cc_ULE,0x09f7ee
09f7ea  sub r0,#0x78
09f7ee  LAB_09f7ee: mov 0xfe82,r0
09f7f2  movbz r0,0xcd46
09f7f6  sub r0,#0x4d
09f7fa  cmp r0,#0x0
09f7fc  jmpr cc_SGE,0x09f802
09f7fe  add r0,#0x78
09f802  LAB_09f802: movbz r1,0xcd46
09f806  sub r1,0xfe82
09f80a  cmp r1,#0x0
09f80c  jmpr cc_SGE,0x09f812
09f80e  add r1,#0x78
09f812  LAB_09f812: cmp r0,r1
09f814  jmpr cc_C,0x09f89c
09f816  neg r0
09f818  jmpr cc_EQ,0x09f834
09f81a  cmp r0,#0x0
09f81c  jmpr cc_SGE,0x09f822
09f81e  add r0,#0x78
09f822  LAB_09f822: mov r1,0xf77c
09f826  mulu r0,r1
09f828  cmp 0xfe0c,0xff1c
09f82c  jmpr cc_NE,0x09f834
09f82e  cmp 0xfe0e,0xf6b6
09f832  jmpr cc_C,0x09f89c
09f834  LAB_09f834: bset 0xff7a.0x7
09f836  jmpr cc_UC,0x09f89c
09f838  LAB_09f838: movbz r0,0xcd46
09f83c  sub r0,r2
09f83e  cmp r0,#0x0
09f840  jmpr cc_SGE,0x09f846
09f842  add r0,#0x78
09f846  LAB_09f846: mov r1,0xfe82
09f84a  sub r1,r2
09f84c  cmp r1,#0x0
09f84e  jmpr cc_SGE,0x09f854
09f850  add r1,#0x78
09f854  LAB_09f854: cmp r0,r1
09f856  jmpr cc_C,0x09f89c
09f858  bset 0xff7a.0x7
09f85a  jmpr cc_UC,0x09f89c
09f85c  LAB_09f85c: jnb 0xfd8c.0x9,0x09f89c
09f860  cmpb RH4,#0x10
09f864  jmpr cc_EQ,0x09f86c
09f866  cmpb RH4,#0x12
09f86a  jmpr cc_NE,0x09f89c
09f86c  LAB_09f86c: movbz r0,0xcd46
09f870  sub r0,r2
09f872  cmp r0,#0x0
09f874  jmpr cc_SGE,0x09f87a
09f876  add r0,#0x78
09f87a  LAB_09f87a: mov r1,#0x4d
09f87e  sub r1,r2
09f880  cmp r1,#0x0
09f882  jmpr cc_SGE,0x09f888
09f884  add r1,#0x78
09f888  LAB_09f888: cmp r0,r1
09f88a  jmpr cc_C,0x09f89c
09f88c  bset 0xfd86.0xf
09f88e  jnb 0xfd86.0x4,0x09f89c
09f892  cmpb RH4,#0x10
09f896  jmpr cc_NE,0x09f89c
09f898  bclr 0xfdec.0xa
09f89a  bset 0xff7a.0x7
09f89c  LAB_09f89c: movbz r2,0xcd46
09f8a0  bmov 0xfd86.0x7,0xfd8c.0x9
09f8a4  LAB_09f8a4: pop 0xfe0e
09f8a6  pop 0xfe0c
09f8a8  pop 0xff0e
09f8aa  pop 0xfe10
09f8ac  reti
*/
