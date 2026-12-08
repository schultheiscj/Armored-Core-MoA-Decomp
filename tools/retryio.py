"""open(), retried: on this machine a file another session's build (or a scanner) holds fails for a moment with
EINVAL or EACCES, and a tool that dies between rewriting a source and restoring it leaves the tree half-edited.
Tools that rewrite sources or headers use `from retryio import open`."""
import builtins
import time


def open(path, *args, **kw):  # noqa: A001
    for i in range(40):
        try:
            return builtins.open(path, *args, **kw)
        except OSError as e:
            if e.errno not in (13, 22) or i == 39:
                raise
            time.sleep(0.25)
