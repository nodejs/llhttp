# How to release a new version of llhttp

## What does releasing involve?

These are the required steps to release a new version of llhttp:

1. Increase the version number.
2. Build it locally.
3. Create a new build and push it to GitHub.
4. Create a new release on GitHub release.

> Do not try to execute the commands in the Makefile manually. This is really error-prone!

## Which commands to run?

First of all, make sure you have [GitHub CLI](https://cli.github.com) installed and configured. While this is not strictly necessary, it will make your life way easier.

As a preliminary check, lint the code, run the build command and execute the test suite locally:

```
npm run lint
npm run build
npm run test
```

If all goes well, you are ready to go!

Before releasing, make sure you are on an up-to-date `main` branch with a clean working tree. Check `git remote -v` and identify the remote that points to `nodejs/llhttp`, not your fork.

To release a new version of llhttp, first increase the version using `npm` and make sure it also executes the `postversion` script. Set `REMOTE` to the official repository's remote name. For example, if it is named `upstream`, run:

```
REMOTE=upstream npm version [major|minor|patch]
```

Replace `[major|minor|patch]` with the appropriate version increment.

The command increases the version, creates a commit and tag, builds the release, updates the `release` branch, creates the `release/v<VERSION>` tag, and pushes to the selected remote. It then returns to `main`.

> This is not a local-only version bump. `REMOTE` defaults to `origin`, regardless of the branches' tracking configuration. If `origin` points to your fork, you must override it to publish to the official repository. The build also removes and regenerates the `build/` and `release/` directories.

> Even thought there is a package on NPM, it is not updated anymore. NEVER RUN `npm publish`!

It's now time to create the release on GitHub. If you DON'T have GitHub CLI available, skip to [Create a GitHub release without GitHub CLI](#create-a-github-release-without-github-cli), otherwise run the following command:

```
GH_REPO=nodejs/llhttp npm run github-release
```

`GH_REPO` explicitly selects the repository used by GitHub CLI. It is independent of `REMOTE` and prevents the release from being created in your fork.

This command will create a draft release on GitHub and then show it in your browser so you can review and publish it. Check the release notes and confirm that the final tag is `release/v<VERSION>`.

Congratulations, you are all set!

## Excluding changes from release notes

Automatically generated release notes use the exclusions in [`.github/release.yml`](../.github/release.yml). Pull requests authored by `dependabot[bot]` or labeled `dependencies` or `skip-changelog` are excluded.

GitHub filters pull requests by label or author, not by commit message prefixes such as `build(...)`. Add `skip-changelog` to other pull requests that should be omitted, or edit the draft notes manually.

Changing the configuration does not update existing draft notes automatically. Regenerate or edit them before publishing.

## Create a GitHub release without GitHub CLI

> From now on, `$VERSION` will be the new version you are trying to create, including the leading letter, for instance `v6.0.9`.

If you don't want to or can't use GitHub CLI, you can still create the release on GitHub following this procedure.

1. Go to GitHub and start creating a new release which targets tag `$VERSION`. Generate the notes using the `Generate release notes` button.

2. At the bottom of the generated notes, make sure the previous and current versions in the notes are correct.
   
   The last line should be something like this: `**Full Changelog**: https://github.com/nodejs/llhttp/compare/v6.0.8...v6.0.9`

   In this case, it says we are creating release `v6.0.9` and we are showing the changes between `v6.0.8` and `v6.0.9`.

3. Change the target of the release to point to the tag `release/$VERSION`.

4. Review and then publish the release.

Congratulations, you are all set!
