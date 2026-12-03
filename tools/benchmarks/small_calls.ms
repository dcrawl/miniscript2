// Many calls to small plain functions with 0-3 args.
add = function(a, b)
    return a + b
end function
inc = function(a)
    return a + 1
end function
mid = function(a, b, c)
    return add(a, b) + c
end function
s = 0
for i in range(1, 1500000)
    s = inc(s)
    s = mid(s, 1, -1)
end for
print s
