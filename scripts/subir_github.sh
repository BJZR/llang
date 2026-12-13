#!/bin/sh
set -eu

USER_GH=${GH_USER:-BJZR}
GH_CRED='!gh auth git-credential'
ROOT=$(cd "$(dirname "$0")/.." && pwd)
cd "$ROOT"

NAME=${1:-$(basename "$ROOT")}
VIS=${2:-private}
MSG=${3:-actualizacion $(date +%Y-%m-%d\ %H:%M)}

command -v gh >/dev/null 2>&1 || {
  echo "falta gh (https://cli.github.com)" >&2
  exit 1
}
gh auth status >/dev/null 2>&1 || {
  echo "gh sin sesion; ejecuta: gh auth login" >&2
  exit 1
}

ACTUAL=$(gh api user --jq .login)
if [ "$ACTUAL" != "$USER_GH" ]; then
  echo "cuenta activa '$ACTUAL'; cambia con: gh auth switch -u $USER_GH" >&2
  exit 1
fi

case "$VIS" in
  private) FLAG=--private ;;
  public) FLAG=--public ;;
  *)
    echo "visibilidad invalida: $VIS (private|public)" >&2
    exit 1
    ;;
esac

if [ ! -d .git ]; then
  git init -b main >/dev/null
fi

if ! git rev-parse --verify -q HEAD >/dev/null; then
  git add -A
  git commit -m "$MSG" >/dev/null
elif [ -n "$(git status --porcelain)" ]; then
  git add -A
  git commit -m "$MSG" >/dev/null
fi

if git remote get-url origin >/dev/null 2>&1; then
  git -c credential.helper="$GH_CRED" push -u origin HEAD
elif gh repo view "$USER_GH/$NAME" >/dev/null 2>&1; then
  git remote add origin "https://github.com/$USER_GH/$NAME.git"
  git -c credential.helper="$GH_CRED" push -u origin HEAD
else
  gh repo create "$USER_GH/$NAME" "$FLAG" --source=. --remote=origin --push
fi

echo "subido: https://github.com/$USER_GH/$NAME"
