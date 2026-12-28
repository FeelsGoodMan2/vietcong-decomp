// pd3d8.dll - sector pruning, I3D_obj/PD8_mesh/PD8_volume destruction, scale & VB/IB upload.

#include <string.h>
#include "driver.h"

// STUB: PD3D8 0x1000f0a0 register allocation in singly-linked list removal
void I3D_obj::PruneSectors()
{
    if (!m_3c)
        return;

    unsigned long numSectors = COM_SPO_GetNumberOfSectors();
    void **sectors = (void **)HeapAlloc(g_heap, 0, numSectors * sizeof(void *));
    COM_SPO_GetAllSectorPointers(sectors, numSectors);

    PD8_link *cur = m_3c;
    while (cur) {
        unsigned long i;
        for (i = 0; i < numSectors; i++) {
            if (cur->m_item == sectors[i])
                break;
        }
        if (i == numSectors) {
            if (cur == m_3c) {
                m_3c = cur->m_next;
                if (cur)
                    HeapFree(g_heap, 0, cur);
                cur = m_3c;
            } else {
                PD8_link *prev = m_3c;
                while (prev->m_next != cur)
                    prev = prev->m_next;
                prev->m_next = cur->m_next;
                if (cur)
                    HeapFree(g_heap, 0, cur);
                cur = prev->m_next;
            }
        } else {
            cur = cur->m_next;
        }
    }
}

// FUNCTION: PD3D8 0x1000fc10
void I3D_obj::Destroy()
{
    if (m_meshes[0])
        g_driver->Vf093((PD8_refObj *)m_meshes[0], (int)this);
    if (m_meshes[1])
        g_driver->Vf093((PD8_refObj *)m_meshes[1], (int)this);

    while (m_38) {
        PD8_nodeLink *n = m_38;
        m_38 = n->m_next;
        if (n)
            HeapFree(g_heap, 0, n);
    }

    while (m_3c) {
        PD8_link *l = m_3c;
        m_3c = l->m_next;
        if (m_item)
            COM_SPO_RemoveItem(l->m_item, this);
        if (l)
            HeapFree(g_heap, 0, l);
    }

    if (m_item) {
        if (((PD8_collision *)m_item)->m_tmpl)
            COM_SPO_FreeCollisionDesignTemplate(((PD8_collision *)m_item)->m_tmpl);
        PD8_collision *col = (PD8_collision *)m_item;
        if (col->m_volume) {
            PD8_volume *vol = col->m_volume;
            void *key = &col->m_childKey;
            if (key) {
                unsigned int i;
                for (i = 0; i < vol->m_numChildren; i++) {
                    if (vol->m_children[i] == key)
                        break;
                }
                vol->m_numChildren--;
                vol->m_children[i] = vol->m_children[vol->m_numChildren];
            }
            if (--vol->m_refs == 0) {
                if (vol->m_parent)
                    vol->m_parent->Release(&vol->m_childKey);
                if (vol->m_children) {
                    HeapFree(g_heap, 0, vol->m_children);
                    vol->m_children = NULL;
                }
                if (vol->m_68) {
                    HeapFree(g_heap, 0, vol->m_68);
                    vol->m_68 = NULL;
                }
                if (vol->m_5c) {
                    HeapFree(g_heap, 0, vol->m_5c);
                    vol->m_5c = NULL;
                }
                if (vol)
                    HeapFree(g_heap, 0, vol);
            }
        }
        if (m_item) {
            HeapFree(g_heap, 0, m_item);
            m_item = NULL;
        }
    }

    if (m_44) {
        SPO_WALKER_Release(m_44);
        m_44 = NULL;
    }

    if (m_34) {
        HeapFree(g_heap, 0, m_34);
        m_34 = NULL;
    }

    if (this)
        delete this;
}

// STUB: PD3D8 0x1000fdd0 register allocation in mesh table shrink; original is void
int PD8_refObj::Release(int a)
{
    if (--m_0c == 0) {
        PD8_mesh *mesh = (PD8_mesh *)this;
        unsigned int i;
        for (i = 0; i < g_numMeshes; i++) {
            if (g_meshes[i] == mesh)
                break;
        }
        if (i < g_numMeshes) {
            g_numMeshes--;
            g_meshes[i] = g_meshes[g_numMeshes];
            if (g_numMeshes <= g_maxMeshes - 500) {
                g_maxMeshes -= 500;
                PD8_mesh **nb;
                if (g_maxMeshes > 0) {
                    nb = (PD8_mesh **)HeapAlloc(g_heap, 0, g_maxMeshes * sizeof(PD8_mesh *));
                    for (unsigned int k = 0; k < g_numMeshes; k++)
                        nb[k] = g_meshes[k];
                } else {
                    nb = NULL;
                }
                if (g_meshes)
                    HeapFree(g_heap, 0, g_meshes);
                g_meshes = nb;
            }
        }

        for (i = 0; i < mesh->m_numBlocks; i++)
            mesh->m_blocks[i].Free();

        if (mesh->m_blocks) {
            HeapFree(g_heap, 0, mesh->m_blocks);
            mesh->m_blocks = NULL;
        }
        if (mesh->m_08) {
            HeapFree(g_heap, 0, (void *)mesh->m_08);
            mesh->m_08 = 0;
        }
        if (mesh)
            HeapFree(g_heap, 0, mesh);
    } else if (a) {
        ((I3D_obj *)a)->m_30 = 0xffffffff;
    }
    return 0;
}

// FUNCTION: PD3D8 0x10011df0
void PD8_volume::Release(void *child)
{
    if (child) {
        unsigned int i;
        for (i = 0; i < m_numChildren; i++) {
            if (m_children[i] == child)
                break;
        }
        m_numChildren--;
        m_children[i] = m_children[m_numChildren];
    }
    if (--m_refs == 0) {
        if (m_parent)
            m_parent->Release(&m_childKey);
        if (m_children) {
            HeapFree(g_heap, 0, m_children);
            m_children = NULL;
        }
        if (m_68) {
            HeapFree(g_heap, 0, m_68);
            m_68 = NULL;
        }
        if (m_5c) {
            HeapFree(g_heap, 0, m_5c);
            m_5c = NULL;
        }
        if (this)
            HeapFree(g_heap, 0, this);
    }
}

// STUB: PD3D8 0x10011ec0 minor branch/float scheduling
void PD8_frame::UpdateScale(S_vector *out)
{
    if ((m_flags & 8) || (m_parent && m_parent->HasFlag8())) {
        for (unsigned int i = 0; i < m_numDeps; i++)
            *m_deps[i] |= 8;
        m_flags &= ~8;
        if (m_parent) {
            m_parent->UpdateScale(&m_worldScale);
            if (m_prs) {
                m_worldScale.x *= m_prs->sx;
                m_worldScale.y *= m_prs->sy;
                m_worldScale.z *= m_prs->sz;
            }
        } else if (m_prs) {
            m_worldScale.x = m_prs->sx;
            m_worldScale.y = m_prs->sy;
            m_worldScale.z = m_prs->sz;
        } else {
            m_worldScale.x = 1.0f;
            m_worldScale.y = 1.0f;
            m_worldScale.z = 1.0f;
        }
        float maxYZ = (m_worldScale.z < m_worldScale.y) ? m_worldScale.y : m_worldScale.z;
        m_maxScale = (m_worldScale.x > maxYZ) ? m_worldScale.x : maxYZ;
    }
    if (out)
        *out = m_worldScale;
}

// FUNCTION: PD3D8 0x10011fc0
void PD8_meshBlock::Free()
{
    if (m_vb) {
        m_vb->Release();
        m_vb = NULL;
    }
    if (m_ib) {
        m_ib->Release();
        m_ib = NULL;
    }
    if (m_54) {
        HeapFree(g_heap, 0, m_54);
        m_54 = NULL;
    }
    if (m_44) {
        HeapFree(g_heap, 0, m_44);
        m_44 = NULL;
    }
    if (m_48) {
        HeapFree(g_heap, 0, m_48);
        m_48 = NULL;
    }
    if (m_4c) {
        HeapFree(g_heap, 0, m_4c);
        m_4c = NULL;
    }
    if (m_50) {
        HeapFree(g_heap, 0, m_50);
        m_50 = NULL;
    }
    if (m_58) {
        HeapFree(g_heap, 0, m_58);
        m_58 = NULL;
    }
    if (m_10) {
        HeapFree(g_heap, 0, m_10);
        m_10 = NULL;
    }
    if (m_mat)
        g_driver->Vf048(m_mat);
    memset(this, 0, sizeof(PD8_meshBlock));
}

// FUNCTION: PD3D8 0x100120a0
void PD8_meshBlock::UploadPosNormColor()
{
    BYTE *data;
    m_vb->Lock(0, 0, &data, 0);
    for (unsigned int i = 0; i < m_0c; i++) {
        *(S_vector *)(data + m_posOff + i * m_vbStride) = m_44[i];
        for (unsigned int k = 0; k < m_2c; k++)
            *(unsigned long *)(data + m_34 + i * m_vbStride + k * 4) = m_48[i * m_2c + k];
        *(S_vector *)(data + m_normOff + i * m_vbStride) = m_4c[i];
    }
    m_vb->Unlock();
}

// FUNCTION: PD3D8 0x10012170
void PD8_meshBlock::UploadUVs()
{
    BYTE *data;
    m_vb->Lock(0, 0, &data, 0);
    for (unsigned int i = 0; i < m_0c; i++) {
        for (unsigned int t = 0; t < m_28; t++) {
            ((unsigned long *)(data + m_3c + i * m_vbStride))[t * 2] =
                ((const unsigned long *)m_50)[(i * m_28 + t) * 2];
            ((unsigned long *)(data + m_3c + i * m_vbStride))[t * 2 + 1] =
                ((const unsigned long *)m_50)[(i * m_28 + t) * 2 + 1];
        }
    }
    m_vb->Unlock();
}

// FUNCTION: PD3D8 0x10012210
void PD8_meshBlock::CreateBuffers()
{
    if (m_vb || m_ib) {
        COM_message("Marek's code failure: FILE: '%s' LINE: %d", "D:\\PTEN\\src\\pd8_obj.cpp", 0xe5b);
        return;
    }
    if (FAILED(g_d3dDevice->CreateVertexBuffer(m_0c * m_vbStride, D3DUSAGE_WRITEONLY, m_5c, 0, &m_vb))) {
        COM_message("Marek's code failure: FILE: '%s' LINE: %d", "D:\\PTEN\\src\\pd8_obj.cpp", 0xe63);
        return;
    }
    UploadPosNormColor();
    UploadUVs();

    if (FAILED(g_d3dDevice->CreateIndexBuffer(m_08 * 6, D3DUSAGE_WRITEONLY, D3DFMT_INDEX16, 0, &m_ib))) {
        COM_message("Marek's code failure: FILE: '%s' LINE: %d", "D:\\PTEN\\src\\pd8_obj.cpp", 0xe6c);
        return;
    }
    BYTE *data;
    if (FAILED(m_ib->Lock(0, m_08 * 6, &data, 0))) {
        COM_message("Marek's code failure: FILE: '%s' LINE: %d", "D:\\PTEN\\src\\pd8_obj.cpp", 0xe72);
        return;
    }
    for (unsigned int i = 0; i < m_08 * 3; i++)
        ((unsigned short *)data)[i] = ((const unsigned short *)m_58)[i];
    if (FAILED(m_ib->Unlock())) {
        COM_message("Marek's code failure: FILE: '%s' LINE: %d", "D:\\PTEN\\src\\pd8_obj.cpp", 0xe7a);
        return;
    }
}

// STUB: PD3D8 0x100123d0 register allocation in lightmap UV copy
void I3D_obj::UpdateLightmapUVs()
{
    PD8_mesh *mesh = m_meshes[1];
    if (!mesh)
        return;

    if (mesh->m_numBlocks > 0) {
        unsigned int i, offset;
        for (i = 0, offset = 0; i < mesh->m_numBlocks;
             i++, offset += sizeof(PD8_meshBlock)) {
            PD8_meshBlock *blk =
                (PD8_meshBlock *)((char *)mesh->m_blocks + offset);
            if (!blk->m_54)
                continue;

            unsigned long lmTex = blk->m_mat->m_4c;
            if (!lmTex || !g_mtex[lmTex])
                continue;

            unsigned int bytes = blk->m_0c * 8;
            unsigned long *tmp =
                (unsigned long *)HeapAlloc(g_heap, 0, bytes);
            memcpy(tmp, blk->m_54, bytes);

            blk = (PD8_meshBlock *)((char *)mesh->m_blocks + offset);
            if (blk->m_54 && blk->m_0c > 0) {
                unsigned int k;
                for (k = 0; k < blk->m_0c; k++) {
                    ((unsigned long *)blk->m_50)
                        [((k + 1) * blk->m_28 - 1) * 2] = tmp[k * 2];
                    ((unsigned long *)blk->m_50)
                        [((k + 1) * blk->m_28 - 1) * 2 + 1] = tmp[k * 2 + 1];
                }
            }

            if (tmp)
                HeapFree(g_heap, 0, tmp);
            blk->UploadUVs();
        }
    }
}
