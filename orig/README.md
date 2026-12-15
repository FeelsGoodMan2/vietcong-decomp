# orig/

Put the original binaries from your own Vietcong 1.60 installation here. They are gitignored and must never be committed.

Copy from the installation:

```
pdcs.dll  pd3d8.dll  logs.dll  game.dll  vietcong_old.exe  vietcong.exe  vcded.exe
```

Verify the hashes against [`data/orig.sha256`](../data/orig.sha256):

```sh
cd orig && sha256sum -c ../data/orig.sha256
```
