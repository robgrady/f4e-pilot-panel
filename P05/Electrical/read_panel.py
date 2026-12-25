"""Read-only monitor for the unmodified v0.11.9 multicast stream. No serial access."""
import argparse
import csv
import socket
import struct
import sys
import time
from pathlib import Path

SYNC = b'\x55' * 4


class Monitor:
    def __init__(self):
        with Path(__file__).with_name('DCS-BIOS map.csv').open(encoding='utf-8-sig') as f:
            self.fields = [(int(r['address_hex'], 16), int(r['mask_hex'], 16),
                            int(r['shift_by']), r['dcs_bios_id'])
                           for r in csv.DictReader(f) if r['address_hex']]
        self.reset()

    def reset(self):
        self.values = {}
        self.observed = {}
        self.pending = None
        self.aircraft = None

    def packet(self, data):
        # v0.11.9 UDP packs complete module write blocks in each datagram.
        # A single frame may span several such packets.
        if data.startswith(SYNC):
            self.pending = {}
            data = data[4:]
        if self.pending is None:
            return
        at = 0
        while at < len(data):
            if len(data) - at < 4:
                self.pending = None
                return
            addr, length = struct.unpack_from('<HH', data, at)
            at += 4
            if (addr % 2 or not length or length % 2 or addr+length > 65536
                    or at+length > len(data)):
                self.pending = None
                return
            for offset in range(0, length, 2):
                word, = struct.unpack_from('<H', data, at+offset)
                self.pending[addr+offset] = word
            at += length
        if 0xfffe not in self.pending:
            return
        self.values.update(self.pending)
        self.pending = None
        name = b''.join(struct.pack('<H', self.values.get(i,0))
                        for i in range(0,24,2)).split(b'\0')[0]
        aircraft = name.decode('ascii', errors='replace')
        if aircraft != self.aircraft:
            self.aircraft = aircraft
            self.observed.clear()
            yield 'Aircraft   '+repr(aircraft)
        if name != b'F-4E-45MC':
            self.values = {k:v for k,v in self.values.items() if k < 24}
            return
        for addr, mask, shift, field in self.fields:
            if addr not in self.values:
                continue
            value = (self.values[addr] & mask) >> shift
            if self.observed.get(field) != value:
                self.observed[field] = value
                yield f'{field:<36} {value:5d}'


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--interface',default='0.0.0.0',
                        help='Local IPv4 address for multicast on PCs with several adapters')
    args = parser.parse_args()
    monitor = Monitor()
    with socket.socket(socket.AF_INET,socket.SOCK_DGRAM,socket.IPPROTO_UDP) as sock:
        sock.setsockopt(socket.SOL_SOCKET,socket.SO_REUSEADDR,1)
        sock.bind(('',5010))
        sock.setsockopt(socket.IPPROTO_IP,socket.IP_ADD_MEMBERSHIP,
                        socket.inet_aton('239.255.50.10')+socket.inet_aton(args.interface))
        sock.settimeout(2)
        print('Listening for F-4E-45MC changes on UDP 5010. Ctrl+C exits.')
        while True:
            try:
                data,_=sock.recvfrom(65535)
            except socket.timeout:
                print('Waiting for DCS-BIOS. Check mission pause, export and network adapter.')
                monitor.reset()
                continue
            for line in monitor.packet(data):
                print(time.strftime('%H:%M:%S'),line,flush=True)


if __name__=='__main__':
    try:
        main()
    except KeyboardInterrupt:
        pass
    except OSError as exc:
        sys.exit('Monitor stopped. '+str(exc))
