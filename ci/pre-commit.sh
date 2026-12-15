#!/bin/sh

# Installing the hook: at root of repo: cd .git/hooks && ln -s ../../ci/pre-commit.sh pre-commit

# stash unstaged changes
# Only pop later if a stash was actually created: when there is nothing to stash (eg: amending a commit message only),
# an unconditional pop would apply an unrelated, pre-existing stash entry instead
old_stash=$(git rev-parse -q --verify refs/stash)
git stash push -k -u -q
new_stash=$(git rev-parse -q --verify refs/stash)

# Run clang format
./ci/clang-format.sh HEAD origin/develop

# Pop stash
if [ "$old_stash" != "$new_stash" ]; then
  git stash pop -q
fi
