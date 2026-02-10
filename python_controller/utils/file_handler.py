# This file can contain utility functions for file operations,
# such as creating directories, checking for file existence, etc.
# For now, it is a placeholder.

import os

def ensure_dir_exists(path: str):
    """Creates a directory if it does not already exist."""
    os.makedirs(os.path.dirname(path), exist_ok=True)