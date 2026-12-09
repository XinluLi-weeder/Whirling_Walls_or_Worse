"""v0.4.0 release acceptance: fresh 1280x720 dedicated development build only.

Exercises the illustrated tutorial, native OSC, all four furniture items,
undo/reset, reconnect, and actual menu quit. Never run in a user's play session.
"""
import json
import socket
import time
from device_bridge import DeviceClient
from osc_bridge import _osc_packet
from test_tutorial import main as tutorial_test


def main():
    tutorial_test()
    c = DeviceClient()
    c.sock.settimeout(2)
    sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    def state(): return c.send({'cmd': 'status'}, timeout=4)
    def stream(angles, yaw=0, pitch=0, acc=0, duration=.6):
        end = time.monotonic() + duration
        while time.monotonic() < end:
            sock.sendto(_osc_packet('/rotary', angles), ('127.0.0.1', 8000))
            sock.sendto(_osc_packet('/imu', [yaw, 0, pitch, acc]), ('127.0.0.1', 8000))
            time.sleep(.02)
    c.send({'cmd': 'ui', 'action': 'start'})
    c.send({'cmd': 'reset'})
    # Rebase after reset, independently of the preceding tutorial test's angles.
    c.send({'cmd': 'ui', 'action': 'controller'})
    stream([0]*5)
    base = state()
    angles = [90, 180, 270, 45, 135]
    stream(angles, 20, 10, duration=.8)
    moved = state()
    assert all(abs(a-b)<.1 for a,b in zip(moved['angles'],angles)), moved
    assert abs((moved['view_yaw']-base['view_yaw']+180)%360-180-50)<1, moved
    assert abs(moved['view_pitch']-base['view_pitch']-20)<1, moved
    targets = {3:[0,90,270,0,180], 4:[180,0,0,0,90],
               5:[0,0,180,90,270], 8:[270,0,0,180,90]}
    restored = []
    for item, target in targets.items():
        # Rebase after each landing; use current displayed angles as controller pose.
        current = state()['angles']
        c.send({'cmd': 'ui', 'action': 'controller'})
        stream(current)
        stream(target)
        s = state()
        assert s['layout_valid'] and s['ready_item']==item, s
        stream(target, acc=8, duration=.08)
        stream(target, acc=0, duration=.1)
        stream(target, acc=-8, duration=.08)
        time.sleep(1.8)
        s = state()
        assert s['joined'][item] and all(s['joined'][i] for i in restored), s
        restored.append(item)
    c.send({'cmd': 'undo'})
    assert not state()['joined'][8]
    c.send({'cmd': 'reset'})
    assert all(not state()['joined'][i] for i in targets)
    time.sleep(2.2)
    assert not state()['controller_online']
    before = state()['angles']
    stream([123]*5)
    s = state()
    assert s['controller_online'] and all(abs(a-b)<.1 for a,b in zip(s['angles'],before)),s
    c.send({'cmd': 'ui', 'action': 'mouse'})
    before = state()
    stream([270]*5, 90, 50)
    after = state()
    assert before['angles']==after['angles'] and before['view_yaw']==after['view_yaw']
    c.send({'cmd': 'ui', 'action': 'menu'})
    c.send({'cmd': 'ui', 'action': 'click', 'x':640, 'y':390})
    assert state()['tutorial_open']
    # A duplicated datagram must advance only one page.
    c.sequence += 1
    payload = {'cmd':'ui','action':'click','x':960,'y':582,
               'session':c.session,'seq':c.sequence,'run_id':c.run_id}
    encoded = json.dumps(payload).encode()
    for _ in range(2):
        c.sock.sendto(encoded, c.address)
        ack = json.loads(c.sock.recvfrom(4096)[0])
    assert ack['status']=='duplicate' and ack['tutorial_page']==1, ack
    c.send({'cmd':'ui','action':'menu'})
    print('PACKAGED_V04_PASS: tutorial, five faces, camera gain, four furniture items, undo/reset, disconnect/reconnect, mouse ignores OSC, diagnostic click deduplication', flush=True)
    c.sequence += 1
    payload = {'cmd':'ui','action':'click','x':640,'y':440,'session':c.session,'seq':c.sequence}
    c.sock.sendto(json.dumps(payload).encode(),c.address)
    time.sleep(1)
    try: state()
    except TimeoutError: print('QUIT_BUTTON_PASS',flush=True)
    else: raise AssertionError('Game did not quit')
    sock.close()


if __name__ == '__main__':
    main()
