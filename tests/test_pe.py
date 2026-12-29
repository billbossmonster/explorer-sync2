import importlib.util
import pathlib
import struct
import unittest
spec=importlib.util.spec_from_file_location("verify_pe", pathlib.Path(__file__).resolve().parents[1]/"tools"/"verify_pe.py")
verify=importlib.util.module_from_spec(spec); spec.loader.exec_module(verify)
def example(machine=0x1c0, subsystem=9):
    b=bytearray(512); b[:2]=b"MZ"; struct.pack_into("<I",b,60,128)
    b[128:132]=b"PE\0\0"; struct.pack_into("<H",b,132,machine); struct.pack_into("<H",b,148,224)
    struct.pack_into("<H",b,152,0x10B); struct.pack_into("<H",b,220,subsystem)
    return bytes(b)
class Verify(unittest.TestCase):
    def test_accept(self): verify.check(example(),"DLL Name: COREDLL.dll")
    def test_wrong_machine(self):
        with self.assertRaises(ValueError): verify.check(example(0x14c),"DLL Name: COREDLL.dll")
    def test_wrong_subsystem(self):
        with self.assertRaises(ValueError): verify.check(example(subsystem=2),"DLL Name: COREDLL.dll")
    def test_extra_dependency(self):
        with self.assertRaises(ValueError): verify.check(example(),"DLL Name: COREDLL.dll\nDLL Name: other.dll")
    def test_short(self):
        with self.assertRaises(ValueError): verify.check(b"MZ","")
