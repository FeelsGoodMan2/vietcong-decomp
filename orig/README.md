# orig/

Sem patří původní binárky z vlastní instalace Vietcongu 1.60. Jsou v `.gitignore`, do repa se nikdy necommitují.

Zkopíruj z instalace:

```
pdcs.dll  pd3d8.dll  logs.dll  game.dll  vietcong_old.exe  vietcong.exe  vcded.exe
```

Hashe ověříš proti [`data/orig.sha256`](../data/orig.sha256):

```sh
cd orig && sha256sum -c ../data/orig.sha256
```
