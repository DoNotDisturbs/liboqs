#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""
Create / extend docs/algorithms/sig/<family>.yml for the NIST additional-signatures
Round-2 families, from the (patched) upstream META files that
copy_from_upstream.py leaves in scripts/copy_from_upstream/repos when run with -k.

scripts/copy_from_upstream/update_upstream_alg_docs.py (run by copy_from_upstream.py)
only *updates* existing docs files and existing implementation entries; it neither
creates the file of a new family nor adds newly integrated implementations
(e.g. gfni / avx512 / arm64). This script fills that gap, after which a second
copy_from_upstream run lets update_upstream_alg_docs.py refresh all fields
(supported platforms, required flags, default implementation, upstream source).

Usage (after scripts/copy_from_upstream/round2/copy_from_upstream_round2.sh):
    LIBOQS_DIR=<liboqs> python3 scripts/copy_from_upstream/round2/sync_round2_docs.py
"""

import os
import sys

import yaml

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
from update_upstream_alg_docs import store_yaml  # noqa: E402  (same formatting as the generator)

LIBOQS_DIR = os.environ.get('LIBOQS_DIR') or os.path.abspath(
    os.path.join(os.path.dirname(__file__), '..', '..', '..'))
CFU = os.path.join(LIBOQS_DIR, 'scripts', 'copy_from_upstream')

FAMILIES = ['faest', 'sdith', 'qruov', 'sqisign', 'mayo', 'uov', 'snova', 'mqom']

# Header of the docs file for families that are new to liboqs.
NEW_FAMILY_HEADERS = {
    'faest': {
        'name': 'FAEST',
        'crypto-assumption': 'Security of AES (FAEST) / the Even-Mansour cipher (FAEST-EM) as one-way function, '
                             'proven with VOLE-in-the-head',
        'website': 'https://faest.info/',
        'spdx-license-identifier': 'MIT',
    },
    'sdith': {
        'name': 'SDitH',
        'crypto-assumption': 'Hardness of the syndrome decoding problem (VOLE-in-the-head variant)',
        'website': 'https://sdith.org/',
        'spdx-license-identifier': 'Unknown (no license file in the NIST Round 2 package; the cover sheet dedicates SDitH to the public domain)',
    },
    'qruov': {
        'name': 'QR-UOV',
        'crypto-assumption': 'Hardness of the quotient-ring unbalanced oil and vinegar (QR-UOV) problem',
        'website': 'http://info.isl.ntt.co.jp/crypt/qruov/',
        'spdx-license-identifier': '0BSD',
    },
    'sqisign': {
        'name': 'SQIsign',
        'crypto-assumption': 'Hardness of computing the endomorphism ring of a supersingular elliptic curve '
                             '(isogeny-based)',
        'website': 'https://sqisign.org/',
        'spdx-license-identifier': 'Apache-2.0 AND LGPL-3.0-or-later AND (LGPL-3.0-or-later OR GPL-2.0-or-later) '
                                   '(SQIsign is Apache-2.0; the bundled DPE header is LGPL-3.0-or-later and the '
                                   'bundled mini-gmp is LGPL-3.0-or-later OR GPL-2.0-or-later)',
    },
}

ROUND2 = {
    'nist-round': 2,
    'spec-version': 'NIST Additional Digital Signatures Round 2',
    'standardization-status': 'Under [NIST](https://csrc.nist.gov/projects/pqc-dig-sig/round-2-additional-signatures) '
                              'consideration (additional signatures, Round 2)',
}


def load(path):
    with open(path, encoding='utf-8') as f:
        return yaml.safe_load(f)


def main():
    instructions = load(os.path.join(CFU, 'copy_from_upstream.yml'))
    upstreams = {u['name']: u for u in instructions['upstreams']}
    families = {f['name']: f for f in instructions['sigs']}

    for fam in FAMILIES:
        if fam not in families:
            print('skipping {} (not in copy_from_upstream.yml)'.format(fam))
            continue
        family = families[fam]
        up = upstreams[family['upstream_location']]
        repo = os.path.join(CFU, 'repos', up['name'])
        if not os.path.isdir(repo):
            sys.exit('missing {} - run copy_from_upstream with -k first'.format(repo))
        docs_path = os.path.join(LIBOQS_DIR, 'docs', 'algorithms', 'sig', fam + '.yml')

        if os.path.exists(docs_path):
            docs = load(docs_path)
        else:
            hdr = NEW_FAMILY_HEADERS[fam]
            docs = {
                'name': hdr['name'],
                'type': 'signature',
                'principal-submitters': [],
                'crypto-assumption': hdr['crypto-assumption'],
                'website': hdr['website'],
                'nist-round': 2,
                'spec-version': ROUND2['spec-version'],
                'standardization-status': ROUND2['standardization-status'],
                'oqs-support-tier': 3,
                'upstream-maintenance': 'Best effort',
                'upstream-statement-url': None,
                'primary-upstream': {
                    'source': '(filled in by update_upstream_alg_docs.py)',
                    'spdx-license-identifier': hdr['spdx-license-identifier'],
                },
                'parameter-sets': [],
            }
        if fam in ('sqisign',) or fam in NEW_FAMILY_HEADERS:
            docs.update({k: v for k, v in ROUND2.items()})

        by_name = {p['name']: p for p in docs['parameter-sets']}
        new_sets = []
        for scheme in family['schemes']:
            meta = load(os.path.join(repo, up['sig_meta_path'].format_map(scheme)))
            if not docs['principal-submitters']:
                docs['principal-submitters'] = meta['principal-submitters']
            ps = by_name.get(scheme['pretty_name_full'])
            if ps is None:
                ps = {
                    'name': scheme['pretty_name_full'],
                    'oqs_alg': 'OQS_SIG_alg_{}_{}'.format(fam, scheme['scheme']),
                    'claimed-nist-level': meta['claimed-nist-level'],
                    'claimed-security': 'EUF-CMA',
                    'length-public-key': meta['length-public-key'],
                    'length-secret-key': meta['length-secret-key'],
                    'length-signature': meta['length-signature'],
                    'implementations-switch-on-runtime-cpu-features': True,
                    'implementations': [],
                }
            known = {i['upstream-id'] for i in ps['implementations']}
            for impl in meta['implementations']:
                if impl['name'] in known:
                    continue
                ps['implementations'].append({
                    'upstream': 'primary-upstream',
                    'upstream-id': impl['name'],
                    'supported-platforms': 'all',
                    'no-secret-dependent-branching-claimed': False,
                    'no-secret-dependent-branching-checked-by-valgrind': False,
                    'large-stack-usage': bool(impl.get('large-stack-usage', False)),
                })
                print('{}: added implementation {}'.format(scheme['pretty_name_full'], impl['name']))
            new_sets.append(ps)
        # keep parameter sets that are not (or no longer) generated, e.g. other upstreams
        names = {p['name'] for p in new_sets}
        docs['parameter-sets'] = new_sets + [p for p in docs['parameter-sets'] if p['name'] not in names]

        store_yaml(docs_path, docs)
        print('wrote', os.path.relpath(docs_path, LIBOQS_DIR))


if __name__ == '__main__':
    main()
