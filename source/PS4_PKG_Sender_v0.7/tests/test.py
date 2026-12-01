import http.client, socket, subprocess, tempfile, time, pathlib, os, hashlib
base=pathlib.Path(__file__).resolve().parent.parent
with tempfile.TemporaryDirectory() as tmp:
    exe=pathlib.Path(tmp)/'host'
    subprocess.run(['cc','-DHOST_TEST','-std=c11','-Wall','-Wextra','-Werror','-I'+str(base/'assets'),'-I'+str(base/'source'),str(base/'source/upload_core.c'),str(base/'tests/host.c'),'-o',str(exe)],check=True)
    proc=subprocess.Popen([str(exe)],cwd=tmp)
    try:
        for _ in range(100):
            try:
                with socket.create_connection(('127.0.0.1',18080),.1): pass
                break
            except OSError: time.sleep(.02)
        else: raise RuntimeError('server not started')
        root=pathlib.Path(tmp)/'test-pkg'
        headers={'Origin':'http://127.0.0.1:18080','X-Pkg-Name':'test.pkg','X-Pkg-Upload':'1','Content-Type':'application/octet-stream'}
        def req(method,path,body=None,h=None):
            c=http.client.HTTPConnection('127.0.0.1',18080,timeout=5);c.request(method,path,body,h or {});r=c.getresponse();out=(r.status,r.read());c.close();return out
        assert req('GET','/')[0]==200; print('PASS: same-origin HTML')
        data=os.urandom(8*1024*1024+13)
        assert req('POST','/upload',data,headers)[0]==201
        assert hashlib.sha256((root/'test.pkg').read_bytes()).digest()==hashlib.sha256(data).digest();print('PASS: 8 MiB + 13 byte transfer; SHA-256 test comparison')
        assert req('POST','/upload',b'new',headers)[0]==409; assert (root/'test.pkg').read_bytes()==data;print('PASS: duplicate protection')
        assert req('POST','/upload',b'x',dict(headers,**{'X-Pkg-Name':'../bad.pkg'}))[0]==400;print('PASS: traversal filename rejection')
        assert req('POST','/upload',b'x',dict(headers,**{'Origin':'https://example.com'}))[0]==403;print('PASS: foreign Origin rejection')
        assert req('GET','/../secret')[0]==404;print('PASS: no arbitrary file serving')
        with socket.create_connection(('127.0.0.1',18080),5) as s:
            s.sendall(b'POST /upload HTTP/1.1\r\nHost: 127.0.0.1:18080\r\nOrigin: http://127.0.0.1:18080\r\nX-Pkg-Name: cut.pkg\r\nX-Pkg-Upload: 1\r\nContent-Type: application/octet-stream\r\nContent-Length: 100\r\n\r\nabc');s.shutdown(socket.SHUT_WR);assert b'400' in s.recv(4096)
        assert not (root/'.cut.pkg.part').exists() and not (root/'cut.pkg').exists();print('PASS: interrupted upload cleanup')
        assert req('POST','/upload',b'x',dict(headers,**{'X-Pkg-Name':'bad.exe'}))[0]==400;print('PASS: extension restriction')
    finally: proc.terminate();proc.wait()
