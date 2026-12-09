"""UI smoke test for a fresh 1280x720 development game; uses loopback diagnostics.

Run only against a dedicated test instance, without a real OSC sender.
Leaves the game on its menu for inspection.
"""
import socket
import time
from device_bridge import DeviceClient
from osc_bridge import _osc_packet


def main():
    c = DeviceClient()
    c.sock.settimeout(2)  # Avoid replaying UI clicks while the first frames load.
    def state(): return c.send({'cmd': 'status'}, timeout=3)
    def click(x, y):
        c.send({'cmd': 'ui', 'action': 'click', 'x': x, 'y': y})
        time.sleep(.2)
        return state()
    def capture():
        c.send({'cmd': 'ui', 'action': 'screenshot'})
        time.sleep(1)
    s = state()
    assert s['menu_open'] and not s['game_started'] and not s['tutorial_open'], s
    s = click(640, 295)  # First start opens tutorial without starting gameplay.
    assert s['tutorial_open'] and s['tutorial_page'] == 0 and not s['game_started'], s
    capture()
    s = click(240, 582)  # Tutorial back.
    assert s['menu_open'] and not s['game_started'], s
    click(640, 380)  # Explicit tutorial menu entry.
    s = click(960, 582)
    assert s['tutorial_open'] and s['tutorial_page'] == 1, s
    capture()
    s = click(700, 582)  # Previous.
    assert s['tutorial_page'] == 0, s
    click(960, 582)
    s = click(960, 582)
    assert s['tutorial_page'] == 2 and not s['game_started'], s
    capture()
    s = click(960, 582)  # Got it / start.
    assert s['game_started'] and not s['menu_open'], s
    c.send({'cmd': 'ui', 'action': 'menu'})
    s = click(640, 335)
    assert s['settings_open'], s
    s = click(640, 335)
    assert s['control_mode'] == 'controller', s
    time.sleep(2.2)
    assert not state()['controller_online'], 'A real controller is sending; stop this test.'
    s = click(640, 390)  # Settings back.
    assert not s['settings_open'] and not s['tutorial_open'], s
    s = click(640, 295)  # Resume.
    assert not s['menu_open'], s
    sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    def stream(angles, acceleration=0, duration=.5):
        end = time.monotonic() + duration
        while time.monotonic() < end:
            sock.sendto(_osc_packet('/rotary', angles), ('127.0.0.1', 8000))
            sock.sendto(_osc_packet('/imu', [0, 0, 0, acceleration]), ('127.0.0.1', 8000))
            time.sleep(.02)
    stream([0]*5)
    target = [0, 90, 270, 0, 180]
    stream(target)
    assert state()['ready_item'] == 3
    capture()  # Physical central prompt.
    stream([0, 110, 270, 0, 180])
    assert state()['ready_item'] == -1
    stream(target)
    c.send({'cmd': 'ui', 'action': 'mouse'})
    assert state()['ready_item'] == 3
    capture()  # Space central prompt.
    c.send({'cmd': 'ui', 'action': 'controller'})
    stream(target)
    stream(target, 8, .08)
    stream(target, 0, .1)
    stream(target, -8, .08)
    time.sleep(1.8)
    s = state()
    assert s['joined'][3] and s['ready_item'] != 3, s
    capture()
    c.send({'cmd': 'ui', 'action': 'menu'})
    click(640, 380)
    assert state()['tutorial_page'] == 0
    capture()  # Tutorial remains accessible after progress.
    click(960, 582)
    capture()
    click(960, 582)
    capture()
    s = click(960, 582)
    assert not s['menu_open'] and s['joined'][3], s
    c.send({'cmd': 'ui', 'action': 'menu'})
    sock.close()
    print('TUTORIAL_PASS: three illustrated pages, next/previous, first start, back, reopen, resume, settings, aligned / unaligned, both prompts, OSC shake restoration')


if __name__ == '__main__':
    main()
