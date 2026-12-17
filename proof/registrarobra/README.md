# Bitcoin Blockchain Provenance (RegistrarObra)

This directory contains independent prior-art proofs anchored in the **Bitcoin mainnet** via [RegistrarObra](https://registrarobra.com.br) (OpenTimestamps / Merkle root anchoring) for **`static-arena-c17` (`ZND-10`)**.

## Bitcoin Mainnet Anchor Summary

| Field | Value |
| :--- | :--- |
| **Bitcoin Block** | `#980431` |
| **Block Timestamp** | `2026-12-16 16:11:14 UTC` (`16/12/2026 13:11:14 BRT`) |
| **Block Hash** | `0000000000000000000064c7885363f3b21fab4d062dfe08822c59845a798615` |
| **Bitcoin Transaction (TXID)** | [`649e5a3540511b4a08b392751b2f48c07128f000c3e2c7defbe2efbcd43c861f`](https://mempool.space/tx/649e5a3540511b4a08b392751b2f48c07128f000c3e2c7defbe2efbcd43c861f) |
| **Declared Author / Holder** | `R. Morbeck` (`Merun Labs Ltda · CNPJ 42.879.955/0001-00`) |

## Anchored Artifacts (`v1.0.0` Prior Art)

| Artifact | SHA-256 | Certificates | OpenTimestamps Proof |
| :--- | :--- | :--- | :--- |
| `ZND-10_Static_Linear_Arenas_Stack_C17_EN.pdf` *(v1.0 EN)* | `b6f4da7298198c69ab7a444bb48567adf1d5cc60e861aba49bf17ec3135dd71d` | [`paper-en/`](paper-en/) (8 languages: `pt-BR`, `en`, `es`, `fr`, `it`, `de`, `zh-CN`, `ja`) | [`ots/prova-blockchain-arquivo-E4D48A93.ots`](ots/prova-blockchain-arquivo-E4D48A93.ots) |
| `ZND-10_Arenas_Estaticas_Pilha_C17_PT-BR.pdf` *(v1.0 PT-BR)* | `34ceef5a7953449f6724e9f11ca83da64ac2ca84548c8e844641a360f7410e56` | [`paper-pt-br/`](paper-pt-br/) (8 languages: `pt-BR`, `en`, `es`, `fr`, `it`, `de`, `zh-CN`, `ja`) | [`ots/prova-blockchain-arquivo-1701E32C.ots`](ots/prova-blockchain-arquivo-1701E32C.ots) |
| `ZND-10_static-arena-c17_v1.0.0.zip` *(v1.0.0 source archive)* | `b2fec4614a0641b2a158aed491c29aa5c5648cf73c59e719caf9e6003d3148f2` | [`source-v1.0.0/`](source-v1.0.0/) (`en`) | [`ots/prova-blockchain-arquivo-CB875A82.ots`](ots/prova-blockchain-arquivo-CB875A82.ots) |

## Independent Verification (Zero Third-Party Trust Required)

### 1. Verify Online
- **Bitcoin Explorer (TX):** https://mempool.space/tx/649e5a3540511b4a08b392751b2f48c07128f000c3e2c7defbe2efbcd43c861f
- **Bitcoin Explorer (Block):** https://mempool.space/block/0000000000000000000064c7885363f3b21fab4d062dfe08822c59845a798615
- **RegistrarObra Public Portal:**
  - Paper EN: https://registrarobra.com.br/verificar?hash=b6f4da7298198c69ab7a444bb48567adf1d5cc60e861aba49bf17ec3135dd71d
  - Paper PT-BR: https://registrarobra.com.br/verificar?hash=34ceef5a7953449f6724e9f11ca83da64ac2ca84548c8e844641a360f7410e56
  - Source `v1.0.0`: https://registrarobra.com.br/verificar?hash=b2fec4614a0641b2a158aed491c29aa5c5648cf73c59e719caf9e6003d3148f2

### 2. Verify Independently via OpenTimestamps (`ots`)
```bash
# Requires opentimestamps-client (`pip install opentimestamps-client`)
ots verify proof/registrarobra/ots/prova-blockchain-arquivo-E4D48A93.ots -f /tmp/v10_anchored.pdf  # extract v1.0 via: git show 4692b64:paper/ZND-10_Static_Linear_Arenas_Stack_C17_EN.pdf
ots verify proof/registrarobra/ots/prova-blockchain-arquivo-1701E32C.ots -f /tmp/v10_anchored.pdf  # extract v1.0 via: git show 4692b64:paper/ZND-10_Arenas_Estaticas_Pilha_C17_PT-BR.pdf
```

> **Version Provenance Note (`v1.0` Anchor vs. `v1.2` PDFs):** The SHA-256 digests and OpenTimestamps (`.ots`) proofs in this directory anchor the **initial `v1.0` release** prior to subsequent `v1.1`/`v1.2` academic revisions. To verify the `.ots` proofs against the exact anchored `v1.0` bytes, extract the `v1.0` file via `git show 4692b64:paper/<file>.pdf > /tmp/v10.pdf` (when present in repository history) or use the original `v1.0` Zenodo archival zip rather than passing the revised `v1.2` PDF in `paper/`.
