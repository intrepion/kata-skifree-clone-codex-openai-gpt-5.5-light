# Slope Free authored coverage

From the repository root with Node 24 and Python 3:

```sh
npm ci --ignore-scripts
npm ci --prefix .github/test-fixtures/slope-free-coverage --ignore-scripts
npm exec -- playwright install --only-shell chromium
node .github/test-fixtures/slope-free-coverage/report.cjs
```

The opt-in Istanbul report runs the HTTP suite plus two regression cases in
headless Chromium over localhost, instrumenting the only authored runtime
module in a temporary directory. It does not run in existing CI or add a gate.

The browser scenarios also cover moving hazards, the yeti, restarting the
same course, left touch cancellation, silent play, and missing canvas
support. To enable Chromium sandboxing on a compatible host, set
`COVERAGE_LOCAL_SANDBOX=1`. Set `COV_REPORT` to write the raw Istanbul map
to a separate file.
