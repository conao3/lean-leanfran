{ print }
/#\[Model\(/ { model = 1 }
model && /function / { body = 1 }
body && /^ *{$/ { print "    \\App\\Trace::$entered[] = __FUNCTION__;"; body = model = 0 }
