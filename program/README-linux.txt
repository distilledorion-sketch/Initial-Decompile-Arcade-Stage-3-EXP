SH-4AGE
=======

Initial D Arcade Stage 1, 2 and 3 as a Linux program: full speed, any
resolution, wide pictures, high frame rates, pads, wheels, and two linked
cabinets over a network or Steam.

You need your own copies of the games.


WHAT YOU NEED

  A 64 bit PC with a Linux from 2024 or newer (glibc 2.38), for example
  Ubuntu 24.04, Fedora 39, Debian 13, or an up to date Arch
  SDL 2 (Ubuntu and Debian: libsdl2-2.0-0, Fedora: sdl2-compat, Arch: sdl2-compat)
  A graphics card and driver with Vulkan 1.3
  About 700 MB of free space for all three games
  Your own dump of the export version of the games you want to play:

    Stage 1    gds-0025a.chd    and    317-0343-com.pic   (set "initdexp")
    Stage 2    gds-0027.chd     and    317-0357-exp.pic   (set "initdv2e")
    Stage 3    gds-0033.chd     and    317-0384-com.pic   (set "initdv3e")

  The .pic file may stay inside its .zip. A .gdi with its tracks works too.
  A BIOS is NOT needed.


HOW TO START

  1. Unpack this folder anywhere.
  2. Start SH-4AGE (in a terminal: ./SH-4AGE).
  3. Press Enter and choose the folder your files are in. All three games are
     found at once, also in folders inside it. This happens once and takes
     about a minute. Your files are only read, never changed.
  4. Left / Right chooses the game, Enter starts it.

  Choosing the folder uses zenity or kdialog. Without them, drag the folder
  onto the window, or use a terminal: ./SH-4AGE --setup /path/to/your/files
  To add another game later: choose it on the start screen and press Enter.


KEYS (F1, Controls changes them)

                      Keyboard        Pad
  Steer               Left / Right    left stick
  Accelerator, OK     Up              right trigger
  Brake, back         Down            left trigger
  Shift up / down     X / Z           RB / LB
  Change view         C               Y
  Start               Enter           Start
  Insert coin         5               Back
  Put your card in    K               D-pad up
  Test / service      F2 / F3
  Menu                F1              right stick click
  Full screen         F11
  Leave the game      Esc

  A wheel is set up with F1, Controls, "Set Up the Wheel".
  The games have the arcade's coins. F1, Enhancements, "Free Play" ends that.
  Any key or button skips the start-up animation. F1, Enhancements, Gameplay
  turns it off.


PLAYING

  Put in coins (5) until the game says you can start, then press Enter.
  "Do you have an Initial D card?": K puts yours in. If you have none yet,
  press Enter; the game then offers you one. Your progress is on the card.
  Everything of yours is in the folder "save". Copy it to keep it.


TWO PLAYERS

  F1, Multiplayer. Both need this program and the same game.
  Same network: one waits, the other searches. Allow it in the firewall.
  Over Steam: start Steam on both PCs with two accounts. One gets a code, the
  other types it. Steam shows that you play "Spacewar". The program uses the
  file libsteam_api.so of one of your Steam games; if you have none, copy one
  beside SH-4AGE.


IF SOMETHING IS WRONG

  Too slow            F1, Enhancements, Presets, "Slow PC"
  "another version"   the Japanese discs and other revisions do not work
  "damaged"           the copy of the disc has an error; make it again
  A game closes       the reason is at the end of save/log_....txt
  Start afresh        delete the folder "data" (games) or "save" (yours)


LICENCE

  Free software under the GNU General Public License; no warranty of any kind.
  The arcade board is Flycast's (https://github.com/flyinghead/flycast),
  changed for these games. Direct3D comes from DXVK
  (https://github.com/doitsujin/dxvk), the font is Roboto. The complete source is in
  source.zip, the licences are in the folder "licences".

  Not connected with or approved by SEGA, Kodansha or Shuichi Shigeno. Initial
  D and the games belong to their owners. Do not pass on the folder "data".
