// Method calls through a 3-level __isa chain, with arguments and self.
Base = {}
Base.x = 0
Base.addTo = function(n)
    self.x = self.x + n
    return self.x
end function
Mid = new Base
Mid.twice = function(n)
    return n * 2
end function
Leaf = new Mid
Leaf.step = function(a, b)
    return self.twice(a) + b
end function
o = new Leaf
t = 0
for i in range(1, 1000000)
    t = t + o.step(i, 1)
    o.addTo(1)
end for
print t + o.x
