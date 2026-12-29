#!/usr/bin/env bash
set -euo pipefail

test -s RELEASE.md
cd packages
images=(Sesh-*-Linux-x86_64.AppImage)
[[ ${#images[@]} == 1 && "${images[0]}" =~ ^Sesh-([0-9]+\.[0-9]+\.[0-9]+)-Linux-x86_64\.AppImage$ ]]
version="${BASH_REMATCH[1]}"
tag="v$version"
files=("Sesh-$version-Windows-x64.zip" "Sesh-$version-macOS-universal.dmg" "${images[0]}")
for file in "${files[@]}"; do
  [[ -f "$file" && -s "$file" && ! -L "$file" ]]
done
sha256sum "${files[@]}" > SHA256SUMS

# A concurrent change on main should be built and tested before it is released.
head="$(gh api "repos/$GH_REPO/git/ref/heads/main" --jq .object.sha)"
if [[ "$head" != "$GITHUB_SHA" ]]; then
  echo "A newer commit is on main. Skipping publication."
  exit 0
fi
tags="$(gh api "repos/$GH_REPO/git/matching-refs/tags/$tag" --jq '.[].ref')"
if grep -Fqx "refs/tags/$tag" <<< "$tags"; then
  echo "Tag $tag already exists. Leaving it unchanged."
  exit 0
fi

# A failed asset upload can leave an unpublished draft. Resume only our exact build.
if info="$(gh release view "$tag" --json isDraft,targetCommitish 2>/dev/null)"; then
  jq -e --arg sha "$GITHUB_SHA" '.isDraft and .targetCommitish == $sha' <<< "$info"
else
  gh release create "$tag" --draft --target "$GITHUB_SHA" --title "Sesh $version" --notes-file ../RELEASE.md
fi
gh release upload "$tag" "${files[@]}" SHA256SUMS --clobber
gh release edit "$tag" --draft=false --latest
