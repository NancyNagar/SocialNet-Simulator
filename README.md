# SocialNet Simulator
=====================

## Overview
This project implements SocialNet, a command-line simulator for a simplified social network backend. The simulator supports user creation, friendship management, adding posts, and retrieving posts. It combines graphs and AVL trees to efficiently manage relationships and content

  - **AVL** (`AVLTree.hpp`) – Stores user posts in sorted order by per-user auto-incrementing post ID (acts as timestamp), allowing efficient insertion and retrieval of most-recent posts.
  - **Graph** (`graphs.hpp`) – Represents the social network: each vertex is a user (lowercased key), and each undirected edge is a friendship.
  - **Main** (`main.cpp`) – Reads commands using istringstream, parses inputs, and calls SocialNet functions to execute operations.
  - **User** (`user.cpp`) –Represents a user vertex: stores the original username (for display), the set of friends (adjacency), and an AVL tree of the user's posts.

## Compilation and Running
Use the provided shell script:
```bash
  chmod +x compile.sh
  ./compile.sh
```
This will build an executable named `SocialNet.out` and automatically run `main.cpp` for `test_commands.txt`.

## Supported commands (exact syntax):
  ADD_USER <username>
  ADD_FRIEND <username1> <username2>
  LIST_FRIENDS <username>
  SUGGEST_FRIENDS <username> <N>
  DEGREES_OF_SEPARATION <username1> <username2>
  ADD_POST <username> "<post content>"
  OUTPUT_POSTS <username> <N>   (use N = -1 to output all posts)

## Notes:
  - Usernames are case-insensitive (lookups will ignore case).
  - Outputs are printed to stdout as per assignment specification.

## Error Handling
  - Duplicate names handled.
  - Requests for posts or friends for non-existent users handled.
  - Invalid commands handled.
  - Invalid usernames handled.
