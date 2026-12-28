#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 The Grachten Racer decomp contributors
# Additional attribution term under GPL section 7(b): see NOTICE.md
"""Send build/progress.json from a build of main to the project website.

Usage: publish_progress.py <progress.json>

Environment:
  PROGRESS_URL       e.g. https://grachtenracer.retrodecomps.nl/api/ingest
  PROGRESS_TOKEN     the site's ingest token (repository secret)
  GITHUB_TOKEN       read-only token for the GitHub API
  GITHUB_REPOSITORY  owner/name
  GITHUB_SHA         the commit that was built
  GITHUB_API_URL     optional, defaults to https://api.github.com

Who gets credit: the author of the merged pull request, the GitHub accounts that
authored its commits, and everyone named in a Co-authored-by trailer with a GitHub
noreply address (12345+login@users.noreply.github.com). A push without a pull
request credits the commit's author. Bots are left out; the site checks that too.
"""
import gzip
import json
import os
import re
import sys
import time
import urllib.error
import urllib.request

API = os.environ.get('GITHUB_API_URL', 'https://api.github.com')
NOREPLY = re.compile(r'^co-authored-by:.*<(?:\d+\+)?([A-Za-z0-9-]+)@users\.noreply\.github\.com>\s*$',
                     re.IGNORECASE | re.MULTILINE)


def github(path):
    req = urllib.request.Request(API + path, headers={
        'Accept': 'application/vnd.github+json',
        'Authorization': f"Bearer {os.environ['GITHUB_TOKEN']}",
        'X-GitHub-Api-Version': '2022-11-28',
        'User-Agent': 'grachtenracer-ci',
    })
    with urllib.request.urlopen(req, timeout=30) as r:
        return json.load(r)


def is_person(user):
    return bool(user) and user.get('type') != 'Bot' and not user['login'].endswith('[bot]')


def trailers(message):
    return NOREPLY.findall(message or '')


MERGE_MESSAGE = re.compile(r'^Merge pull request #(\d+) ')
LOOKUP_TRIES = 6
LOOKUP_WAIT = 10  # seconds


def merged_pull(repo, sha, commit):
    """The pull request that the commit merged, or None.

    The merge queue pushes main before GitHub links the merge commit to its
    pull request, and the link can take minutes when GitHub is slow (PRs #112
    and #117 were published with nobody to credit). So ask a few times, and
    then fall back to the "Merge pull request #N" message, accepted only when
    that pull request's head is a parent of the commit.
    """
    for attempt in range(LOOKUP_TRIES):
        pulls = [p for p in github(f'/repos/{repo}/commits/{sha}/pulls') if p.get('merged_at')]
        if pulls:
            pulls.sort(key=lambda p: p.get('merge_commit_sha') != sha)
            return pulls[0]
        if attempt + 1 < LOOKUP_TRIES:
            time.sleep(LOOKUP_WAIT)
    m = MERGE_MESSAGE.match(commit['commit']['message'] or '')
    if m:
        p = github(f'/repos/{repo}/pulls/{m.group(1)}')
        if p['head']['sha'] in [parent['sha'] for parent in commit.get('parents', [])]:
            return p
    return None


def credit(repo, sha):
    """Return (pr dict or None, list of logins)."""
    commit = github(f'/repos/{repo}/commits/{sha}')
    logins = []
    pr = None
    p = merged_pull(repo, sha, commit)
    if p:
        pr = {'number': p['number'], 'title': p['title'][:300], 'author': p['user']['login']}
        if is_person(p['user']):
            logins.append(p['user']['login'])
        page = 1
        while True:
            commits = github(f"/repos/{repo}/pulls/{p['number']}/commits?per_page=100&page={page}")
            for c in commits:
                if is_person(c.get('author')):
                    logins.append(c['author']['login'])
                logins += trailers(c['commit']['message'])
            if len(commits) < 100 or page >= 3:
                break
            page += 1
    elif is_person(commit.get('author')):
        logins.append(commit['author']['login'])
    # The merged commit itself: a squash merge collects the trailers here.
    logins += trailers(commit['commit']['message'])

    seen, result = set(), []
    for login in logins:
        if login.lower() not in seen and not login.endswith('[bot]'):
            seen.add(login.lower())
            result.append(login)
    return pr, result


def post(url, token, body):
    data = gzip.compress(json.dumps(body).encode())
    for attempt in range(1, 6):
        req = urllib.request.Request(url, data=data, method='POST', headers={
            'Authorization': f'Bearer {token}',
            'Content-Type': 'application/json',
            'Content-Encoding': 'gzip',
            'User-Agent': 'grachtenracer-ci',
        })
        try:
            with urllib.request.urlopen(req, timeout=60) as r:
                return r.status, json.load(r)
        except urllib.error.HTTPError as e:
            detail = e.read().decode(errors='replace')[:500]
            if e.code < 500 and e.code != 429:
                sys.exit(f'The site refused the progress report ({e.code}): {detail}')
            print(f'Attempt {attempt}: HTTP {e.code} {detail}', file=sys.stderr)
        except (urllib.error.URLError, TimeoutError) as e:
            print(f'Attempt {attempt}: {e}', file=sys.stderr)
        time.sleep(min(60, 5 * 2 ** attempt))
    sys.exit('Could not reach the site after 5 attempts.')


def main():
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    repo, sha = os.environ['GITHUB_REPOSITORY'], os.environ['GITHUB_SHA']
    with open(sys.argv[1]) as f:
        progress = json.load(f)
    pr, contributors = credit(repo, sha)
    body = {'commit': sha, 'pr': pr, 'contributors': contributors, 'progress': progress}
    status, result = post(os.environ['PROGRESS_URL'], os.environ['PROGRESS_TOKEN'], body)
    where = f" (PR #{pr['number']})" if pr else ''
    print(f'Published {sha[:7]}{where}: HTTP {status}')
    print('Credited: ' + (', '.join(contributors) or 'nobody'))
    print(json.dumps(result, indent=2))


if __name__ == '__main__':
    main()
