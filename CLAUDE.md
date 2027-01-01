# Instructions for Claude

## Changes to master

- Every change goes to `master` through a pull request. Never push to
  `master` directly, however small the change is.
- The author of the commits is Grzegorz Mazur (`grzegorzmazur` on GitHub),
  with the name and the address of the earlier commits on `master`, and Claude
  is a co-author: the message ends with a line
  `Co-Authored-By: Claude <noreply@anthropic.com>`.
- To set the author for a clone:

  ```bash
  git config author.name "$(git log -1 --format=%an --author='Grzegorz Mazur' origin/master)"
  git config author.email "$(git log -1 --format=%ae --author='Grzegorz Mazur' origin/master)"
  ```
