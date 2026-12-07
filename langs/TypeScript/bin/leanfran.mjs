#!/usr/bin/env node
import { runBin } from "../dist/bootstrap.js"

const code = await runBin(process.argv.slice(2), process.argv[1])
process.exit(code)
